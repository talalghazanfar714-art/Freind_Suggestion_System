// MainWindow_build.cpp
//
// Creates every widget (buttons, lists, labels ...) and puts them in place.
// Nothing here changes data: see MainWindow_actions.cpp for what the buttons do.
// Colors are NOT set here: they come from Theme.cpp.

#include "MainWindow.h"

#include "GraphView.h"
#include "Helpers.h"
#include "Settings.h"
#include "Theme.h"

#include <QComboBox>
#include <QFrame>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPixmap>
#include <QPushButton>
#include <QShortcut>
#include <QStatusBar>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(Graph& g, Database& db) : graph(g), database(db) {
    setWindowTitle(Settings::appTitle + "  -  " + Settings::authors);
    resize(1320, 840);
    setMinimumSize(1150, 740);
    statusBar()->setContentsMargins(12, 3, 12, 3);

    buildUi();
    addShortcuts();
    refreshAll();
    showMessage(QString("Ready. %1 user(s) loaded from the database.").arg(graph.userCount()), false);
}

// ===========================================================================
// The whole window: header on top, three columns below
// ===========================================================================

void MainWindow::buildUi() {
    QWidget* page = new QWidget(this);
    page->setObjectName("page");
    QVBoxLayout* pageLayout = new QVBoxLayout(page);
    pageLayout->setContentsMargins(0, 0, 0, 0);
    pageLayout->setSpacing(0);
    pageLayout->addWidget(buildHeader());

    QWidget* body = new QWidget(page);
    QHBoxLayout* columns = new QHBoxLayout(body);
    columns->setContentsMargins(16, 16, 16, 16);
    columns->setSpacing(16);
    columns->addWidget(buildLeftPanel());
    columns->addWidget(buildCenterPanel(), 1);      // the middle column takes all spare width
    columns->addWidget(buildRightPanel());
    pageLayout->addWidget(body, 1);

    setCentralWidget(page);
    setStyleSheet(Theme::styleSheet());             // black + gold look (Theme.cpp)
}

// A button with a style: "" = gold, "secondary" = gold outline, "danger" = red outline
QPushButton* MainWindow::makeButton(const QString& text, const QString& objectName,
                                    const QString& variant, const QString& toolTip, QWidget* parent) {
    QPushButton* button = new QPushButton(text, parent);
    button->setObjectName(objectName);
    if (!variant.isEmpty()) {
        button->setProperty("variant", variant);
    }
    button->setToolTip(toolTip);
    button->setCursor(Qt::PointingHandCursor);
    return button;
}

// ===========================================================================
// The black header bar: logo, title, and live numbers
// ===========================================================================

QWidget* MainWindow::buildHeader() {
    QFrame* header = new QFrame(this);
    header->setObjectName("header");
    QHBoxLayout* layout = new QHBoxLayout(header);
    layout->setContentsMargins(22, 11, 22, 11);
    layout->setSpacing(18);

    // University logo. It is drawn at twice the size and shrunk, so it stays sharp.
    QLabel* logo = new QLabel(header);
    logo->setObjectName("logoLabel");
    QPixmap pixmap(":/logo.png");
    pixmap = pixmap.scaledToHeight(100, Qt::SmoothTransformation);
    pixmap.setDevicePixelRatio(2);
    logo->setPixmap(pixmap);
    layout->addWidget(logo);

    // Title and subtitle (the texts come from Settings.h)
    QVBoxLayout* titles = new QVBoxLayout();
    titles->setSpacing(2);
    QLabel* title = new QLabel(Settings::appTitle, header);
    title->setObjectName("title");
    QLabel* subtitle = new QLabel(Settings::subtitle + "     |     " + Settings::authors + "     |     " +
                                      Settings::subject, header);
    subtitle->setObjectName("subtitle");
    titles->addWidget(title);
    titles->addWidget(subtitle);
    layout->addLayout(titles);

    layout->addStretch(1);

    // Live numbers on the right (filled in by refreshStats)
    statsLabel = new QLabel(header);
    statsLabel->setObjectName("stats");
    statsLabel->setTextFormat(Qt::RichText);
    statsLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    statsLabel->setMinimumWidth(280);               // room for a long name in "Most connected"
    layout->addWidget(statsLabel);
    return header;
}

// ===========================================================================
// Left column: add a user, choose two users, all users, data buttons
// ===========================================================================

QWidget* MainWindow::buildLeftPanel() {
    QWidget* panel = new QWidget(this);
    panel->setFixedWidth(310);
    QVBoxLayout* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    // --- 1. Add a user ---
    QGroupBox* userBox = new QGroupBox("1. Add a user", panel);
    QVBoxLayout* userLayout = new QVBoxLayout(userBox);
    nameEdit = new QLineEdit(userBox);
    nameEdit->setObjectName("nameEdit");
    nameEdit->setPlaceholderText("Type a name, e.g. Ali");
    QPushButton* addUserButton = makeButton("Add user", "addUserButton", "", "Add this person (or press Enter)", userBox);
    userLayout->addWidget(nameEdit);
    userLayout->addWidget(addUserButton);
    connect(addUserButton, &QPushButton::clicked, this, [this]() { addUser(); });
    connect(nameEdit, &QLineEdit::returnPressed, this, [this]() { addUser(); });
    layout->addWidget(userBox);

    // --- 2. Choose two users, then decide what to do with them ---
    QGroupBox* pairBox = new QGroupBox("2. Choose two users", panel);
    QVBoxLayout* pairLayout = new QVBoxLayout(pairBox);
    userA = new QComboBox(pairBox);
    userA->setObjectName("userACombo");
    userB = new QComboBox(pairBox);
    userB->setObjectName("userBCombo");
    pairLayout->addWidget(userA);
    pairLayout->addWidget(userB);

    QPushButton* friendButton = makeButton("Make them friends", "addFriendshipButton", "",
                                           "Add a friendship between the two chosen users", pairBox);
    pairLayout->addWidget(friendButton);
    connect(friendButton, &QPushButton::clicked, this, [this]() { addFriendship(); });

    QHBoxLayout* pairRow = new QHBoxLayout();
    pairRow->setSpacing(8);
    QPushButton* connectionButton = makeButton("Find path", "connectionButton", "secondary",
                                               "How are the two users connected? (shortest chain of friends)", pairBox);
    QPushButton* mutualButton = makeButton("Mutual", "mutualButton", "secondary",
                                           "Which friends do the two users have in common?", pairBox);
    pairRow->addWidget(connectionButton);
    pairRow->addWidget(mutualButton);
    pairLayout->addLayout(pairRow);
    connect(connectionButton, &QPushButton::clicked, this, [this]() { findConnection(); });
    connect(mutualButton, &QPushButton::clicked, this, [this]() { showMutualFriends(); });
    layout->addWidget(pairBox);

    // --- All users: search box, list, delete button ---
    usersBox = new QGroupBox("All users", panel);
    QVBoxLayout* usersLayout = new QVBoxLayout(usersBox);
    searchEdit = new QLineEdit(usersBox);
    searchEdit->setObjectName("searchEdit");
    searchEdit->setPlaceholderText("Search users...");
    searchEdit->setClearButtonEnabled(true);
    userList = new QListWidget(usersBox);
    userList->setObjectName("userList");
    userList->setAlternatingRowColors(true);
    deleteUserButton = makeButton("Delete selected user", "deleteUserButton", "danger",
                                  "Delete the selected user and all of their friendships", usersBox);
    usersLayout->addWidget(searchEdit);
    usersLayout->addWidget(userList, 1);
    usersLayout->addWidget(deleteUserButton);
    connect(searchEdit, &QLineEdit::textChanged, this, [this](const QString&) { refreshUserWidgets(); });
    connect(userList, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        selectUser(item->data(Qt::UserRole).toString().toStdString());     // the name is stored inside the item
    });
    connect(deleteUserButton, &QPushButton::clicked, this, [this]() { deleteSelectedUser(); });
    layout->addWidget(usersBox, 1);

    // --- Data buttons ---
    QHBoxLayout* dataRow = new QHBoxLayout();
    dataRow->setSpacing(8);
    QPushButton* sampleButton = makeButton("Load sample data", "loadSampleButton", "secondary",
                                           "Add an example network of 12 people", panel);
    QPushButton* clearButton = makeButton("Clear all data", "clearButton", "danger",
                                          "Delete every user and friendship", panel);
    dataRow->addWidget(sampleButton);
    dataRow->addWidget(clearButton);
    layout->addLayout(dataRow);

    QPushButton* exportButton = makeButton("Export to CSV file", "exportButton", "secondary",
                                           "Save all users and friendships in a spreadsheet file (Ctrl+E)", panel);
    layout->addWidget(exportButton);
    connect(exportButton, &QPushButton::clicked, this, [this]() { exportCsv(); });
    connect(sampleButton, &QPushButton::clicked, this, [this]() { loadSampleData(); });
    connect(clearButton, &QPushButton::clicked, this, [this]() { clearAllData(); });

    return panel;
}

// ===========================================================================
// Middle column: the graph drawing and the result bar under it
// ===========================================================================

QWidget* MainWindow::buildCenterPanel() {
    QFrame* card = new QFrame(this);
    card->setObjectName("graphCard");
    QVBoxLayout* layout = new QVBoxLayout(card);
    layout->setContentsMargins(1, 1, 1, 1);
    layout->setSpacing(0);

    graphView = new GraphView(card);
    graphView->setObjectName("graphView");
    graphView->onUserClicked = [this](const std::string& user) { selectUser(user); };
    layout->addWidget(graphView, 1);

    // The result of "Connection path" / "Mutual friends" appears here (hidden until used).
    resultLabel = new QLabel(card);
    resultLabel->setObjectName("resultLabel");
    resultLabel->setTextFormat(Qt::RichText);
    resultLabel->setWordWrap(true);
    resultLabel->hide();
    layout->addWidget(resultLabel);

    return card;
}

// ===========================================================================
// Right column: the selected user, their friends, suggestions / top connected
// ===========================================================================

QWidget* MainWindow::buildRightPanel() {
    QWidget* panel = new QWidget(this);
    panel->setFixedWidth(400);
    QVBoxLayout* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    selectedLabel = new QLabel(panel);
    selectedLabel->setObjectName("selectedLabel");
    selectedLabel->setTextFormat(Qt::RichText);
    selectedLabel->setWordWrap(true);
    layout->addWidget(selectedLabel);

    // --- Friends of the selected user ---
    QGroupBox* friendsBox = new QGroupBox("Friends", panel);
    QVBoxLayout* friendsLayout = new QVBoxLayout(friendsBox);
    friendList = new QListWidget(friendsBox);
    friendList->setObjectName("friendList");
    friendList->setAlternatingRowColors(true);
    removeFriendButton = makeButton("Remove selected friend", "removeFriendButton", "secondary",
                                    "End the friendship with the friend you clicked", friendsBox);
    removeFriendButton->setEnabled(false);
    friendsLayout->addWidget(friendList);
    friendsLayout->addWidget(removeFriendButton);
    connect(removeFriendButton, &QPushButton::clicked, this, [this]() { removeSelectedFriend(); });
    connect(friendList, &QListWidget::currentRowChanged, this,
            [this](int row) { removeFriendButton->setEnabled(row >= 0); });
    connect(friendList, &QListWidget::itemDoubleClicked, this,
            [this](QListWidgetItem* item) { selectUser(item->text().toStdString()); });   // jump to that friend
    layout->addWidget(friendsBox, 2);

    // --- Two tabs: "People you may know" and "Top connected" ---
    QFrame* tabCard = new QFrame(panel);
    tabCard->setObjectName("card");
    QVBoxLayout* tabCardLayout = new QVBoxLayout(tabCard);
    tabCardLayout->setContentsMargins(12, 8, 12, 12);
    QTabWidget* tabs = new QTabWidget(tabCard);
    tabs->setObjectName("rightTabs");
    tabs->addTab(buildSuggestionsTab(tabs), "Suggestions");
    tabs->addTab(buildTopConnectedTab(tabs), "Top");
    tabs->addTab(buildGroupsTab(tabs), "Groups");
    tabs->addTab(buildLogTab(tabs), "Log");
    tabCardLayout->addWidget(tabs);
    layout->addWidget(tabCard, 3);

    return panel;
}

// Tab 1: the table of suggestions, and the button to accept one.
QWidget* MainWindow::buildSuggestionsTab(QWidget* parent) {
    QWidget* tab = new QWidget(parent);
    QVBoxLayout* layout = new QVBoxLayout(tab);
    layout->setContentsMargins(0, 8, 0, 0);
    layout->setSpacing(8);

    suggestionHint = new QLabel(tab);
    suggestionHint->setObjectName("hint");
    suggestionHint->setWordWrap(true);
    layout->addWidget(suggestionHint);

    suggestionTable = new QTableWidget(0, 3, tab);
    suggestionTable->setObjectName("suggestionTable");
    suggestionTable->setHorizontalHeaderLabels({"Person", "Mutual", "Through"});
    suggestionTable->verticalHeader()->setVisible(false);
    suggestionTable->horizontalHeader()->setStretchLastSection(true);
    suggestionTable->setColumnWidth(0, 105);
    suggestionTable->setColumnWidth(1, 62);
    suggestionTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    suggestionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    suggestionTable->setSelectionMode(QAbstractItemView::SingleSelection);
    suggestionTable->setAlternatingRowColors(true);
    suggestionTable->setShowGrid(false);
    layout->addWidget(suggestionTable, 1);

    addSuggestedButton = makeButton("Add selected person as friend", "addSuggestedButton", "",
                                    "Make the selected user friends with the highlighted person (or double-click a row)", tab);
    layout->addWidget(addSuggestedButton);
    connect(addSuggestedButton, &QPushButton::clicked, this, [this]() { addSuggestedFriend(); });
    connect(suggestionTable, &QTableWidget::cellDoubleClicked, this, [this](int, int) { addSuggestedFriend(); });
    return tab;
}

// Tab 2: the users with the most friends (click one to select it).
QWidget* MainWindow::buildTopConnectedTab(QWidget* parent) {
    QWidget* tab = new QWidget(parent);
    QVBoxLayout* layout = new QVBoxLayout(tab);
    layout->setContentsMargins(0, 8, 0, 0);
    layout->setSpacing(8);

    QLabel* hint = new QLabel(QString("The %1 users with the most friends. Click one to select it.")
                                  .arg(Settings::topConnectedCount), tab);
    hint->setObjectName("hint");
    hint->setWordWrap(true);
    layout->addWidget(hint);

    topList = new QListWidget(tab);
    topList->setObjectName("topList");
    topList->setAlternatingRowColors(true);
    layout->addWidget(topList, 1);
    connect(topList, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        selectUser(item->data(Qt::UserRole).toString().toStdString());
    });
    return tab;
}

// Tab 3: separate groups of people (BFS finds the connected components).
QWidget* MainWindow::buildGroupsTab(QWidget* parent) {
    QWidget* tab = new QWidget(parent);
    QVBoxLayout* layout = new QVBoxLayout(tab);
    layout->setContentsMargins(0, 8, 0, 0);
    layout->setSpacing(8);

    groupSummary = new QLabel(tab);
    groupSummary->setObjectName("hint");
    groupSummary->setTextFormat(Qt::RichText);
    groupSummary->setWordWrap(true);
    layout->addWidget(groupSummary);

    groupList = new QListWidget(tab);
    groupList->setObjectName("groupList");
    groupList->setAlternatingRowColors(true);
    groupList->setWordWrap(true);
    layout->addWidget(groupList, 1);
    connect(groupList, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        selectUser(item->data(Qt::UserRole).toString().toStdString());     // first person of the group
    });
    return tab;
}

// Tab 4: what you did in this session (newest on top).
QWidget* MainWindow::buildLogTab(QWidget* parent) {
    QWidget* tab = new QWidget(parent);
    QVBoxLayout* layout = new QVBoxLayout(tab);
    layout->setContentsMargins(0, 8, 0, 0);
    layout->setSpacing(8);

    QLabel* hint = new QLabel("Activity log: everything done since the program started.", tab);
    hint->setObjectName("hint");
    hint->setWordWrap(true);
    layout->addWidget(hint);

    logList = new QListWidget(tab);
    logList->setObjectName("logList");
    logList->setAlternatingRowColors(true);
    logList->setWordWrap(true);
    layout->addWidget(logList, 1);
    return tab;
}

// Keyboard shortcuts
void MainWindow::addShortcuts() {
    connect(new QShortcut(QKeySequence("Ctrl+N"), this), &QShortcut::activated, this, [this]() {
        nameEdit->setFocus();                       // jump to "Add a user"
    });
    connect(new QShortcut(QKeySequence("Ctrl+F"), this), &QShortcut::activated, this, [this]() {
        searchEdit->setFocus();                     // jump to the search box
    });
    connect(new QShortcut(QKeySequence("Ctrl+E"), this), &QShortcut::activated, this, [this]() { exportCsv(); });
    connect(new QShortcut(QKeySequence(Qt::Key_Delete), userList), &QShortcut::activated, this,
            [this]() { deleteSelectedUser(); });    // Delete key in the user list
}
