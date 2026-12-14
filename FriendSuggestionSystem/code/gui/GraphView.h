// GraphView.h
//
// A widget that DRAWS the friendship graph:
//   - every user is a circle, every friendship is a line
//   - the selected user, their friends and their suggestions get different looks
//   - clicking a circle selects that user

#pragma once

#include <QPointF>
#include <QWidget>

#include <functional>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "../graph/Graph.h"

class GraphView : public QWidget {
public:
    explicit GraphView(QWidget* parent = nullptr);

    // Tell the view what to draw, then it repaints itself.
    //   selectedUser   : the user shown in gold ("" = nobody)
    //   suggestions    : the "people you may know" of that user (name + mutual friends)
    //   connectionPath : a chain of users to highlight (see "Connection path")
    void setData(const Graph* graph, const std::string& selectedUser,
                 const std::vector<std::pair<std::string, int>>& suggestions,
                 const std::vector<std::string>& connectionPath = {});

    // The main window sets this to be told when a user is clicked.
    std::function<void(const std::string&)> onUserClicked;

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

private:
    void calculatePositions();                         // put the users on a circle
    std::string userAt(const QPointF& point) const;    // which user is at this point?
    void drawEdges(QPainter& painter) const;           // friendship lines
    void drawPath(QPainter& painter) const;            // the highlighted connection
    void drawNodes(QPainter& painter) const;           // user circles and names
    void drawLegend(QPainter& painter) const;          // the key at the bottom

    const Graph* graph = nullptr;
    std::string selected;
    std::vector<std::string> path;                     // highlighted connection (may be empty)
    std::map<std::string, int> mutualCount;            // suggested person -> mutual friends
    std::map<std::string, QPointF> positions;          // user -> where it is drawn
};
