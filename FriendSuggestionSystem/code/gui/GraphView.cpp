// GraphView.cpp

#include "GraphView.h"

#include "Theme.h"

#include <QFontMetrics>
#include <QMouseEvent>
#include <QPainter>
#include <QRadialGradient>

#include <algorithm>
#include <cmath>

static const double kNodeRadius = 20;       // size of an ordinary circle
static const double kSelectedRadius = 26;   // the selected user is bigger

GraphView::GraphView(QWidget* parent) : QWidget(parent) {
    setMinimumSize(430, 380);
    setMouseTracking(true);                  // so the cursor can change on hover
}

void GraphView::setData(const Graph* newGraph, const std::string& selectedUser,
                        const std::vector<std::pair<std::string, int>>& suggestions,
                        const std::vector<std::string>& connectionPath) {
    graph = newGraph;
    selected = selectedUser;
    path = connectionPath;
    mutualCount.clear();
    for (const auto& s : suggestions) {
        mutualCount[s.first] = s.second;
    }
    update();                                // ask Qt to repaint
}

// ===========================================================================
// Where is everybody? Users are placed evenly around a circle.
// ===========================================================================

void GraphView::calculatePositions() {
    positions.clear();
    if (graph == nullptr) {
        return;
    }
    std::vector<std::string> users = graph->getUsers();
    if (users.empty()) {
        return;
    }

    QRectF area = QRectF(rect()).adjusted(55, 35, -55, -75);   // leave room for names + legend
    QPointF center = area.center();
    double radius = std::min(area.width(), area.height()) / 2;
    const double pi = 3.14159265358979;

    for (size_t i = 0; i < users.size(); i++) {
        if (users.size() == 1) {
            positions[users[i]] = center;
            continue;
        }
        double angle = -pi / 2 + 2 * pi * static_cast<double>(i) / static_cast<double>(users.size());
        positions[users[i]] = QPointF(center.x() + radius * std::cos(angle),
                                      center.y() + radius * std::sin(angle));
    }
}

std::string GraphView::userAt(const QPointF& point) const {
    for (const auto& entry : positions) {
        double dx = entry.second.x() - point.x();
        double dy = entry.second.y() - point.y();
        if (std::sqrt(dx * dx + dy * dy) <= kSelectedRadius + 2) {
            return entry.first;
        }
    }
    return "";
}

// ===========================================================================
// Mouse
// ===========================================================================

void GraphView::mousePressEvent(QMouseEvent* event) {
    calculatePositions();
    std::string user = userAt(event->position());
    if (!user.empty() && onUserClicked) {
        onUserClicked(user);
    }
}

void GraphView::mouseMoveEvent(QMouseEvent* event) {
    calculatePositions();
    bool overUser = !userAt(event->position()).empty();
    setCursor(overUser ? Qt::PointingHandCursor : Qt::ArrowCursor);
}

// ===========================================================================
// Painting
// ===========================================================================

void GraphView::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Background: black with a soft warm glow in the middle.
    QRadialGradient glow(rect().center(), std::max(width(), height()) * 0.65);
    glow.setColorAt(0, QColor(Theme::panelAlt));
    glow.setColorAt(1, QColor(Theme::background));
    painter.fillRect(rect(), glow);

    calculatePositions();

    if (graph == nullptr || positions.empty()) {
        QFont big = font();
        big.setPointSize(12);
        painter.setFont(big);
        painter.setPen(QColor(Theme::textMuted));
        painter.drawText(rect(), Qt::AlignCenter,
                         "No users yet.\n\nAdd a user on the left,\nor press \"Load sample data\".");
        return;
    }

    drawEdges(painter);
    drawPath(painter);
    drawNodes(painter);
    drawLegend(painter);
}

// Friendships. Three kinds of lines:
//   gold         = the selected user's own friendships
//   dashed light = the path "friend -> suggested person" (how a suggestion was found)
//   dark grey    = everything else
void GraphView::drawEdges(QPainter& painter) const {
    struct Edge { QPointF from, to; int kind; };       // kind: 0 grey, 1 dashed, 2 gold
    std::vector<Edge> edges;

    for (const std::string& user : graph->getUsers()) {
        for (const std::string& other : graph->getFriends(user)) {
            if (user > other) {
                continue;                              // draw each friendship only once
            }
            int kind = 0;
            if (!selected.empty()) {
                bool touchesSelected = (user == selected || other == selected);
                bool userIsFriend = graph->areFriends(selected, user);
                bool otherIsFriend = graph->areFriends(selected, other);
                bool pathToSuggestion = (userIsFriend && mutualCount.count(other) > 0) ||
                                        (otherIsFriend && mutualCount.count(user) > 0);
                if (touchesSelected) kind = 2;
                else if (pathToSuggestion) kind = 1;
            }
            edges.push_back({positions.at(user), positions.at(other), kind});
        }
    }

    // Draw the grey lines first so the colored ones end up on top.
    for (int kind = 0; kind <= 2; kind++) {
        for (const Edge& e : edges) {
            if (e.kind != kind) {
                continue;
            }
            QColor color = (kind == 2) ? QColor(Theme::gold)
                         : (kind == 1) ? QColor(Theme::goldLight)
                                       : QColor(Theme::edgeNormal);
            QPen pen(color, kind == 0 ? 1.6 : 3);
            if (kind == 1) {
                pen.setStyle(Qt::DashLine);
            }
            painter.setPen(pen);
            painter.drawLine(e.from, e.to);
        }
    }
}

// The connection between two users: a thick pale line with a gold glow.
void GraphView::drawPath(QPainter& painter) const {
    QColor glow(Theme::gold);
    glow.setAlpha(70);

    for (int pass = 0; pass < 2; pass++) {
        painter.setPen(pass == 0 ? QPen(glow, 13, Qt::SolidLine, Qt::RoundCap)
                                 : QPen(QColor(Theme::pathColor), 5, Qt::SolidLine, Qt::RoundCap));
        for (size_t i = 0; i + 1 < path.size(); i++) {
            if (positions.count(path[i]) > 0 && positions.count(path[i + 1]) > 0) {
                painter.drawLine(positions.at(path[i]), positions.at(path[i + 1]));
            }
        }
    }
}

// Each user is a circle with their first letter, and their name underneath.
//   selected user : solid gold, bigger, with a soft glow
//   friend        : off-white
//   suggestion    : black with a gold ring, plus a badge with the mutual-friend count
//   everyone else : grey
void GraphView::drawNodes(QPainter& painter) const {
    QFont nameFont = font();
    nameFont.setPointSize(9);
    QFontMetrics metrics(nameFont);

    for (const auto& entry : positions) {
        const std::string& user = entry.first;
        QPointF center = entry.second;

        // 1) Decide the look from the user's role.
        QColor fill(Theme::nodeOther), border(Theme::background), letter(Theme::text);
        double radius = kNodeRadius;
        double borderWidth = 2.5;
        bool isSuggestion = (user != selected && mutualCount.count(user) > 0);

        if (user == selected) {
            fill = QColor(Theme::gold);
            border = QColor(Theme::text);
            letter = QColor(Theme::dark);
            radius = kSelectedRadius;
            borderWidth = 3;
        } else if (!selected.empty() && graph->areFriends(selected, user)) {
            fill = QColor(Theme::text);
            letter = QColor(Theme::dark);
        } else if (isSuggestion) {
            fill = QColor(Theme::background);
            border = QColor(Theme::gold);
            letter = QColor(Theme::gold);
            borderWidth = 3;
        }

        // 2) A soft glow behind the selected user.
        if (user == selected) {
            QColor glow(Theme::gold);
            glow.setAlpha(55);
            painter.setPen(Qt::NoPen);
            painter.setBrush(glow);
            painter.drawEllipse(center, radius + 11, radius + 11);
        }

        // 3) Users on the connection path get an outer ring.
        if (std::find(path.begin(), path.end(), user) != path.end()) {
            painter.setPen(QPen(QColor(Theme::pathColor), 3.5));
            painter.setBrush(Qt::NoBrush);
            painter.drawEllipse(center, radius + 6, radius + 6);
        }

        // 4) The circle with the first letter inside.
        painter.setPen(QPen(border, borderWidth));
        painter.setBrush(fill);
        painter.drawEllipse(center, radius, radius);

        QString name = QString::fromStdString(user);
        QFont letterFont = font();
        letterFont.setBold(true);
        letterFont.setPointSize(11);
        painter.setFont(letterFont);
        painter.setPen(letter);
        painter.drawText(QRectF(center.x() - radius, center.y() - radius, 2 * radius, 2 * radius),
                         Qt::AlignCenter, name.left(1).toUpper());

        // 5) The name under the circle.
        painter.setFont(nameFont);
        painter.setPen(QColor(Theme::text));
        QString label = metrics.elidedText(name, Qt::ElideRight, 90);
        painter.drawText(QRectF(center.x() - 50, center.y() + radius + 3, 100, 18),
                         Qt::AlignHCenter | Qt::AlignTop, label);

        // 6) Suggestions get a small gold badge with the number of mutual friends.
        if (isSuggestion) {
            QPointF badge(center.x() + radius * 0.8, center.y() - radius * 0.8);
            painter.setPen(QPen(QColor(Theme::background), 2));
            painter.setBrush(QColor(Theme::gold));
            painter.drawEllipse(badge, 9.5, 9.5);
            QFont badgeFont = font();
            badgeFont.setBold(true);
            badgeFont.setPointSize(8);
            painter.setFont(badgeFont);
            painter.setPen(QColor(Theme::dark));
            painter.drawText(QRectF(badge.x() - 10, badge.y() - 10, 20, 20), Qt::AlignCenter,
                             QString::number(mutualCount.at(user)));
        }
    }
}

// The key at the bottom: what each look means.
void GraphView::drawLegend(QPainter& painter) const {
    struct Item { QColor fill, border; QString text; };
    const Item items[] = {
        {QColor(Theme::gold),       QColor(Theme::text),       "Selected user"},
        {QColor(Theme::text),       QColor(Theme::background), "Friend"},
        {QColor(Theme::pathColor),  QColor(Theme::gold),       "Connection path"},
        {QColor(Theme::background), QColor(Theme::gold),       "You may know (number = mutual friends)"},
        {QColor(Theme::nodeOther),  QColor(Theme::background), "Other"},
    };

    QFont legendFont = font();
    legendFont.setPointSize(8);
    painter.setFont(legendFont);
    QFontMetrics metrics(legendFont);

    // Two rows at the bottom-left of the view.
    double x = 16, y = height() - 40;
    int index = 0;
    for (const Item& item : items) {
        if (index == 3) {
            x = 16;
            y += 19;
        }
        painter.setPen(QPen(item.border, 1.6));
        painter.setBrush(item.fill);
        painter.drawEllipse(QPointF(x + 5, y + 8), 5, 5);
        painter.setPen(QColor(Theme::textMuted));
        painter.drawText(QPointF(x + 17, y + 12), item.text);
        x += 17 + metrics.horizontalAdvance(item.text) + 20;
        index++;
    }
}
