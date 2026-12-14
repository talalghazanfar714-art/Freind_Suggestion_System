// MainWindow_refresh.cpp
//
// Updates everything that is shown on screen so it matches the Graph.
// The actions (MainWindow_actions.cpp) call refreshAll() after every change.

#include "MainWindow.h"

#include "GraphView.h"
#include "Helpers.h"
#include "Settings.h"
#include "Theme.h"

#include <QComboBox>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QDateTime>
#include <QStatusBar>
#include <QTableWidget>

// Everything: used after any change of the data.
void MainWindow::refreshAll() {
    if (!selected.empty() && !graph.hasUser(selected)) {
        selected.clear();                // the selected user was deleted
    }
    connectionPath.clear();
    resultText.clear();

    refreshUserWidgets();
    refreshDetails();
    refreshStats();
    refreshTopConnected();
    refreshGroups();
}

// The "All users" list (with the search filter) and the two drop-down boxes.
void MainWindow::refreshUserWidgets() {
    QString filter = searchEdit->text().trimmed();
    std::vector<std::string> users = graph.getUsers();

    userList->clear();
    int shown = 0;
    for (const std::string& name : users) {
        QString text = toQString(name);
        if (!filter.isEmpty() && !text.contains(filter, Qt::CaseInsensitive)) {
            continue;
        }
        int friendCount = static_cast<int>(graph.getFriends(name).size());
        QListWidgetItem* item = new QListWidgetItem(QString("%1   (%2)").arg(text).arg(friendCount));
        item->setData(Qt::UserRole, text);          // the pure name, used when the item is clicked
        userList->addItem(item);
        if (name == selected) {
            userList->setCurrentItem(item);
        }
        shown++;
    }
    usersBox->setTitle(filter.isEmpty() ? QString("All users (%1)").arg(users.size())
                                        : QString("All users (%1 of %2)").arg(shown).arg(users.size()));
    deleteUserButton->setEnabled(!users.empty());

    // Drop-down boxes: keep the old choice if that user still exists.
    QString oldA = userA->currentText();
    QString oldB = userB->currentText();
    userA->clear();
    userB->clear();
    for (const std::string& name : users) {
        userA->addItem(toQString(name));
        userB->addItem(toQString(name));
    }
    if (userA->findText(oldA) >= 0) userA->setCurrentText(oldA);
    if (userB->findText(oldB) >= 0) userB->setCurrentText(oldB);
    makeDropDownsDifferent();
}

// So that "Make them friends" does not start with the same person twice.
void MainWindow::makeDropDownsDifferent() {
    if (userA->count() >= 2 && userA->currentText() == userB->currentText()) {
        userB->setCurrentIndex((userA->currentIndex() + 1) % userB->count());
    }
}

// The right column, the result bar and the drawing (everything that depends on `selected`).
void MainWindow::refreshDetails() {
    // --- Friends list ---
    friendList->clear();
    suggestionTable->setRowCount(0);

    std::vector<std::pair<std::string, int>> suggestions;
    if (selected.empty()) {
        selectedLabel->setText("<span style='color:#A59E8A'>Click a user to see their friends and suggestions.</span>");
        suggestionHint->setText("Select a user (in the list or in the drawing).");
        addSuggestedButton->setEnabled(false);
    } else {
        std::vector<std::string> friends = graph.getFriends(selected);
        selectedLabel->setText(QString("Selected user: %1  <span style='color:#A59E8A; font-size:13px'>&nbsp;%2 friend(s)</span>")
                                   .arg(htmlBold(selected)).arg(friends.size()));
        for (const std::string& name : friends) {
            friendList->addItem(toQString(name));
        }

        // --- People you may know (BFS in Graph.cpp) ---
        suggestions = graph.suggestFriends(selected);
        suggestionHint->setText(suggestions.empty()
                                    ? QString("No suggestions for %1 yet.").arg(htmlBold(selected))
                                    : QString("Friends of %1's friends, the most mutual friends first.").arg(htmlBold(selected)));
        suggestionHint->setTextFormat(Qt::RichText);

        suggestionTable->setRowCount(static_cast<int>(suggestions.size()));
        for (int row = 0; row < static_cast<int>(suggestions.size()); row++) {
            const std::string& person = suggestions[row].first;
            std::vector<std::string> through = graph.mutualFriends(selected, person);
            QString throughText;
            for (const std::string& name : through) {
                throughText += (throughText.isEmpty() ? "" : ", ") + toQString(name);
            }
            suggestionTable->setItem(row, 0, new QTableWidgetItem(toQString(person)));
            suggestionTable->setItem(row, 1, new QTableWidgetItem(QString::number(suggestions[row].second)));
            suggestionTable->setItem(row, 2, new QTableWidgetItem(throughText));
        }
        if (!suggestions.empty()) {
            suggestionTable->selectRow(0);
        }
        addSuggestedButton->setEnabled(!suggestions.empty());
    }
    removeFriendButton->setEnabled(false);

    // --- Result bar under the drawing ---
    resultLabel->setText(resultText);
    resultLabel->setVisible(!resultText.isEmpty());

    // --- The drawing ---
    graphView->setData(&graph, selected, suggestions, connectionPath);
}

// The numbers in the header bar.
void MainWindow::refreshStats() {
    QString text = QString("<span style='color:#F3EEDF'><b>%1</b> users &middot; <b>%2</b> friendships</span>")
                       .arg(graph.userCount()).arg(graph.friendshipCount());

    std::vector<std::pair<std::string, int>> top = graph.topConnected(1);
    if (!top.empty() && top[0].second > 0) {
        text += QString("<br><span style='color:#A59E8A; font-size:13px'>Most connected: <span style='color:#D4AF37'>%1</span> (%2 friends)</span>")
                    .arg(toQString(top[0].first).toHtmlEscaped()).arg(top[0].second);
    }
    statsLabel->setText(text);
}

// The "Top connected" tab.
void MainWindow::refreshTopConnected() {
    topList->clear();
    int rank = 1;
    for (const auto& entry : graph.topConnected(Settings::topConnectedCount)) {
        QListWidgetItem* item = new QListWidgetItem(
            QString("%1.   %2   -   %3 friend(s)").arg(rank).arg(toQString(entry.first)).arg(entry.second));
        item->setData(Qt::UserRole, toQString(entry.first));
        topList->addItem(item);
        rank++;
    }
}

// Message in the status bar at the bottom: gold = fine, red = problem.
void MainWindow::showMessage(const QString& text, bool isError) {
    statusBar()->setStyleSheet(QString("QStatusBar { color: %1; }")
                                   .arg(isError ? Theme::danger : Theme::gold));
    statusBar()->showMessage(text);

    // also keep it in the "Log" tab (newest first, at most 100 lines)
    logList->insertItem(0, QDateTime::currentDateTime().toString("HH:mm:ss") + "   " + text);
    logList->item(0)->setForeground(QColor(isError ? Theme::danger : Theme::text));
    while (logList->count() > 100) {
        delete logList->takeItem(logList->count() - 1);
    }
}

// The "Groups" tab: who is connected to whom (Graph::communities, BFS).
void MainWindow::refreshGroups() {
    groupList->clear();
    std::vector<std::vector<std::string>> groups = graph.communities();

    int alone = 0;
    int number = 1;
    for (const std::vector<std::string>& group : groups) {
        if (group.size() == 1) {
            alone++;
        }
        QString names;
        for (const std::string& name : group) {
            names += (names.isEmpty() ? "" : ", ") + toQString(name);
        }
        QListWidgetItem* item = new QListWidgetItem(
            QString("Group %1  (%2 people)\n%3").arg(number).arg(group.size()).arg(names));
        item->setData(Qt::UserRole, toQString(group.front()));
        groupList->addItem(item);
        number++;
    }

    double average = graph.userCount() == 0 ? 0.0 : 2.0 * graph.friendshipCount() / graph.userCount();
    groupSummary->setText(QString("<b>%1</b> group(s), <b>%2</b> user(s) without friends. "
                                  "On average a user has <b>%3</b> friends. Click a group to select its first person.")
                              .arg(groups.size()).arg(alone).arg(average, 0, 'f', 1));
}
