// MainWindow_actions.cpp
//
// What happens when the user clicks a button. Every action follows the same steps:
//   1. check the input        2. change the Graph        3. save to the Database
//   4. refreshAll()  (MainWindow_refresh.cpp)            5. show a message

#include "MainWindow.h"

#include "GraphView.h"
#include "Helpers.h"
#include "SampleData.h"
#include "Settings.h"

#include <QComboBox>
#include <QLineEdit>
#include <QListWidget>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QStandardPaths>
#include <QTextStream>
#include <QTableWidget>

// Runs a database change. If it fails, shows the error and returns false.
bool MainWindow::saveChange(const std::function<void()>& change) {
    try {
        change();
        return true;
    } catch (const std::exception& error) {
        showMessage(QString("Database error: ") + error.what(), true);
        return false;
    }
}

// Select a user: they are drawn in gold and their friends/suggestions are shown.
void MainWindow::selectUser(const std::string& name) {
    if (!graph.hasUser(name)) {
        return;
    }
    selected = name;
    userA->setCurrentText(toQString(name));
    makeDropDownsDifferent();
    refreshDetails();
}

// ---------------------------------------------------------------------------
// Users
// ---------------------------------------------------------------------------

void MainWindow::addUser() {
    QString text = nameEdit->text().trimmed();
    if (text.isEmpty()) {
        showMessage("Please type a name first.", true);
        return;
    }
    if (text.size() > Settings::maxNameLength) {
        showMessage(QString("The name is too long (maximum %1 letters).").arg(Settings::maxNameLength), true);
        return;
    }
    // "ali" and "Ali" are the same person
    for (const std::string& existing : graph.getUsers()) {
        if (toQString(existing).compare(text, Qt::CaseInsensitive) == 0) {
            showMessage(QString("\"%1\" already exists.").arg(toQString(existing)), true);
            return;
        }
    }

    std::string name = text.toStdString();
    if (!saveChange([&]() { database.saveUser(name); })) {
        return;
    }
    graph.addUser(name);
    nameEdit->clear();
    refreshAll();
    selectUser(name);
    showMessage(QString("Added user %1.").arg(text), false);
}

void MainWindow::deleteSelectedUser() {
    QListWidgetItem* item = userList->currentItem();
    if (item == nullptr) {
        showMessage("Click a user in the list first.", true);
        return;
    }
    std::string name = item->data(Qt::UserRole).toString().toStdString();

    QMessageBox::StandardButton answer = QMessageBox::question(
        this, "Delete user",
        QString("Delete %1 and all of their friendships?").arg(toQString(name)),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes) {
        return;
    }

    if (!saveChange([&]() { database.deleteUser(name); })) {
        return;
    }
    graph.removeUser(name);
    if (selected == name) {
        selected.clear();
    }
    refreshAll();
    showMessage(QString("Deleted user %1.").arg(toQString(name)), false);
}

// ---------------------------------------------------------------------------
// Friendships
// ---------------------------------------------------------------------------

void MainWindow::addFriendship() {
    std::string a = userA->currentText().toStdString();
    std::string b = userB->currentText().toStdString();

    if (a.empty() || b.empty()) {
        showMessage("Add at least two users first.", true);
        return;
    }
    if (a == b) {
        showMessage("Please choose two different users.", true);
        return;
    }
    if (graph.areFriends(a, b)) {
        showMessage(QString("%1 and %2 are already friends.").arg(toQString(a), toQString(b)), true);
        return;
    }

    if (!saveChange([&]() { database.saveFriendship(a, b); })) {
        return;
    }
    graph.addFriendship(a, b);
    refreshAll();
    selectUser(a);
    showMessage(QString("%1 and %2 are now friends.").arg(toQString(a), toQString(b)), false);
}

// Accept the highlighted row of "People you may know".
void MainWindow::addSuggestedFriend() {
    int row = suggestionTable->currentRow();
    if (selected.empty() || row < 0) {
        showMessage("Click a person in the suggestion table first.", true);
        return;
    }
    std::string other = suggestionTable->item(row, 0)->text().toStdString();
    std::string me = selected;

    if (!saveChange([&]() { database.saveFriendship(me, other); })) {
        return;
    }
    graph.addFriendship(me, other);
    refreshAll();
    selectUser(me);
    showMessage(QString("%1 and %2 are now friends.").arg(toQString(me), toQString(other)), false);
}

void MainWindow::removeSelectedFriend() {
    QListWidgetItem* item = friendList->currentItem();
    if (selected.empty() || item == nullptr) {
        showMessage("Click a friend in the Friends list first.", true);
        return;
    }
    std::string other = item->text().toStdString();
    std::string me = selected;

    if (!saveChange([&]() { database.deleteFriendship(me, other); })) {
        return;
    }
    graph.removeFriendship(me, other);
    refreshAll();
    selectUser(me);
    showMessage(QString("%1 and %2 are no longer friends.").arg(toQString(me), toQString(other)), false);
}

// ---------------------------------------------------------------------------
// Questions about two users (nothing is changed or saved)
// ---------------------------------------------------------------------------

// Shortest chain of friends between the two chosen users (BFS, see Graph.cpp)
void MainWindow::findConnection() {
    std::string a = userA->currentText().toStdString();
    std::string b = userB->currentText().toStdString();
    if (a.empty() || b.empty() || a == b) {
        showMessage("Choose two different users first.", true);
        return;
    }

    std::vector<std::string> path = graph.shortestPath(a, b);
    if (path.empty()) {
        connectionPath.clear();
        resultText = QString("%1 and %2 are not connected (no chain of friends between them).")
                         .arg(htmlBold(a), htmlBold(b));
    } else if (path.size() == 2) {
        connectionPath = path;
        resultText = QString("%1 and %2 are direct friends.").arg(htmlBold(a), htmlBold(b));
    } else {
        connectionPath = path;
        QStringList names;
        for (const std::string& person : path) {
            names << htmlBold(person);
        }
        resultText = QString("Connection: %1  (%2 steps)").arg(names.join("  &rarr;  ")).arg(path.size() - 1);
    }
    refreshDetails();
}

// Friends that the two chosen users have in common
void MainWindow::showMutualFriends() {
    std::string a = userA->currentText().toStdString();
    std::string b = userB->currentText().toStdString();
    if (a.empty() || b.empty() || a == b) {
        showMessage("Choose two different users first.", true);
        return;
    }

    connectionPath.clear();
    std::vector<std::string> mutual = graph.mutualFriends(a, b);
    if (mutual.empty()) {
        resultText = QString("%1 and %2 have no mutual friends.").arg(htmlBold(a), htmlBold(b));
    } else {
        QStringList names;
        for (const std::string& person : mutual) {
            names << htmlBold(person);
        }
        resultText = QString("Mutual friends of %1 and %2: %3").arg(htmlBold(a), htmlBold(b), names.join(", "));
    }
    refreshDetails();
}

// ---------------------------------------------------------------------------
// Whole data set
// ---------------------------------------------------------------------------

// Adds the example network from SampleData.h (people that already exist are skipped).
void MainWindow::loadSampleData() {
    bool ok = saveChange([&]() {
        for (const char* user : SampleData::users) {
            database.saveUser(user);
        }
        for (const auto& pair : SampleData::friendships) {
            database.saveFriendship(pair[0], pair[1]);
        }
    });
    if (!ok) {
        return;
    }
    for (const char* user : SampleData::users) {
        graph.addUser(user);
    }
    for (const auto& pair : SampleData::friendships) {
        graph.addFriendship(pair[0], pair[1]);
    }
    refreshAll();
    selectUser(SampleData::firstUser);
    showMessage("Sample data loaded. Click a user to see suggestions.", false);
}

void MainWindow::clearAllData() {
    if (graph.userCount() == 0) {
        showMessage("There is nothing to clear.", true);
        return;
    }
    QMessageBox::StandardButton answer = QMessageBox::question(
        this, "Clear all data", "Delete ALL users and friendships?",
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes) {
        return;
    }

    if (!saveChange([&]() { database.clearAll(); })) {
        return;
    }
    graph.clear();
    selected.clear();
    refreshAll();
    showMessage("All data deleted.", false);
}

// ---------------------------------------------------------------------------
// Export: a .csv file opens in Excel. Each line is  user,friend
// A user without friends gets a line with an empty friend column.
// ---------------------------------------------------------------------------

bool MainWindow::writeCsv(const QString& fileName) {
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    QTextStream out(&file);
    out << "user,friend\n";
    for (const std::string& user : graph.getUsers()) {
        std::vector<std::string> friends = graph.getFriends(user);
        if (friends.empty()) {
            out << toQString(user) << ",\n";
        }
        for (const std::string& other : friends) {
            if (user < other) {                     // write each friendship only once
                out << toQString(user) << "," << toQString(other) << "\n";
            }
        }
    }
    return true;
}

void MainWindow::exportCsv() {
    QString start = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/friendships.csv";
    QString fileName = QFileDialog::getSaveFileName(this, "Export to CSV", start, "CSV file (*.csv)");
    if (fileName.isEmpty()) {
        return;                                     // the user pressed Cancel
    }
    if (writeCsv(fileName)) {
        showMessage("Exported to " + QDir::toNativeSeparators(fileName), false);
    } else {
        showMessage("Could not write the file " + fileName, true);
    }
}
