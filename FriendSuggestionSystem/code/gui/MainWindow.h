// MainWindow.h
//
// The window the user sees (the front end). It talks to the Graph (data structure)
// and the Database (SQLite), but contains no graph or database logic itself.
//
// The code of this class is split into three files, so each one stays short:
//
//   MainWindow_build.cpp    creates the widgets and puts them in place   ("what is on screen")
//   MainWindow_actions.cpp  what each button does                         ("what happens on a click")
//   MainWindow_refresh.cpp  updates lists, table, drawing and numbers     ("what is shown after a change")
//
//   (right column tabs: Suggestions | Top connected | Groups | Log)
//   +-----------------+----------------------------+-------------------+
//   |  1. Add user    |                            |  Selected user    |
//   |  2. Two users   |     the graph drawing      |  Friends          |
//   |  All users      |      + result bar          |  Suggestions /    |
//   |  Data buttons   |                            |  Top connected    |
//   +-----------------+----------------------------+-------------------+

#pragma once

#include <QMainWindow>
#include <QString>

#include <functional>
#include <string>
#include <vector>

#include "../database/Database.h"
#include "../graph/Graph.h"

class QComboBox;
class QGroupBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class QTableWidget;
class GraphView;

class MainWindow : public QMainWindow {
public:
    MainWindow(Graph& graph, Database& database);

private:
    // ===== MainWindow_build.cpp: creating the widgets =====
    void buildUi();
    QWidget* buildHeader();
    QWidget* buildLeftPanel();
    QWidget* buildCenterPanel();
    QWidget* buildRightPanel();
    QWidget* buildSuggestionsTab(QWidget* parent);
    QWidget* buildTopConnectedTab(QWidget* parent);
    QWidget* buildGroupsTab(QWidget* parent);
    QWidget* buildLogTab(QWidget* parent);
    void addShortcuts();
    QPushButton* makeButton(const QString& text, const QString& objectName, const QString& variant,
                            const QString& toolTip, QWidget* parent);

    // ===== MainWindow_actions.cpp: what the buttons do =====
    void addUser();
    void addFriendship();
    void addSuggestedFriend();
    void removeSelectedFriend();
    void deleteSelectedUser();
    void findConnection();
    void showMutualFriends();
    void loadSampleData();
    void clearAllData();
    void exportCsv();                                       // asks for a file name
    bool writeCsv(const QString& fileName);                 // writes users + friendships
    void selectUser(const std::string& name);
    bool saveChange(const std::function<void()>& change);   // runs a change, shows an error if it fails

    // ===== MainWindow_refresh.cpp: updating what is shown =====
    void refreshAll();
    void refreshUserWidgets();     // "All users" list and the two drop-down boxes
    void refreshDetails();         // friends, suggestions, result bar and the drawing
    void refreshStats();           // the numbers in the black header bar
    void refreshTopConnected();    // the "Top connected" tab
    void refreshGroups();          // the "Groups" tab
    void makeDropDownsDifferent(); // so the two drop-down boxes do not start with the same user
    void showMessage(const QString& text, bool isError);

    // ===== Data =====
    Graph& graph;
    Database& database;
    std::string selected;                       // the user currently selected ("" = nobody)
    std::vector<std::string> connectionPath;    // result of "Connection path" (drawn in the graph)
    QString resultText;                         // the sentence shown in the result bar

    // ===== Widgets (Qt deletes them for us when the window closes) =====
    GraphView* graphView = nullptr;
    QLabel* statsLabel = nullptr;
    QLabel* resultLabel = nullptr;
    QLineEdit* nameEdit = nullptr;
    QLineEdit* searchEdit = nullptr;
    QComboBox* userA = nullptr;
    QComboBox* userB = nullptr;
    QGroupBox* usersBox = nullptr;
    QListWidget* userList = nullptr;
    QPushButton* deleteUserButton = nullptr;
    QLabel* selectedLabel = nullptr;
    QListWidget* friendList = nullptr;
    QPushButton* removeFriendButton = nullptr;
    QLabel* suggestionHint = nullptr;
    QTableWidget* suggestionTable = nullptr;
    QPushButton* addSuggestedButton = nullptr;
    QListWidget* topList = nullptr;
    QLabel* groupSummary = nullptr;
    QListWidget* groupList = nullptr;
    QListWidget* logList = nullptr;
};
