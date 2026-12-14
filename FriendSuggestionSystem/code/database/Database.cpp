// Database.cpp

#include "Database.h"

#include <QDir>
#include <QFileInfo>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

#include <stdexcept>

// Runs a prepared query and stops with an error message if it fails.
static void execute(QSqlQuery& query) {
    if (!query.exec()) {
        throw std::runtime_error(query.lastError().text().toStdString());
    }
}

// ===========================================================================
// Opening and closing
// ===========================================================================

Database::Database(const QString& fileName) {
    QDir().mkpath(QFileInfo(fileName).absolutePath());      // make sure the folder exists

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connectionName);
    db.setDatabaseName(fileName);
    if (!db.open()) {
        throw std::runtime_error("Cannot open database: " + db.lastError().text().toStdString());
    }

    // Create the tables the first time (does nothing if they already exist).
    QSqlQuery users(db);
    users.prepare("CREATE TABLE IF NOT EXISTS users("
                  "  user_id INTEGER PRIMARY KEY,"
                  "  name    TEXT UNIQUE NOT NULL)");
    execute(users);

    QSqlQuery friendships(db);
    friendships.prepare("CREATE TABLE IF NOT EXISTS friendships("
                        "  user1_id INTEGER NOT NULL,"
                        "  user2_id INTEGER NOT NULL,"
                        "  PRIMARY KEY(user1_id, user2_id))");
    execute(friendships);
}

Database::~Database() {
    {
        QSqlDatabase db = QSqlDatabase::database(connectionName);
        db.close();
    }
    QSqlDatabase::removeDatabase(connectionName);
}

// ===========================================================================
// STORE
// ===========================================================================

void Database::saveUser(const std::string& name) {
    QSqlQuery query(QSqlDatabase::database(connectionName));
    query.prepare("INSERT OR IGNORE INTO users(name) VALUES(?)");
    query.addBindValue(QString::fromStdString(name));       // ? keeps names like O'Neil safe
    execute(query);
}

void Database::saveFriendship(const std::string& a, const std::string& b) {
    // Look up the id of each name, then store the pair of ids.
    QSqlQuery query(QSqlDatabase::database(connectionName));
    query.prepare("INSERT OR IGNORE INTO friendships(user1_id, user2_id) "
                  "SELECT u1.user_id, u2.user_id FROM users u1, users u2 "
                  "WHERE u1.name = ? AND u2.name = ?");
    query.addBindValue(QString::fromStdString(a));
    query.addBindValue(QString::fromStdString(b));
    execute(query);
}

// ===========================================================================
// DELETE
// ===========================================================================

void Database::deleteFriendship(const std::string& a, const std::string& b) {
    // The pair may be stored as (a, b) or (b, a), so remove either order.
    QSqlQuery query(QSqlDatabase::database(connectionName));
    query.prepare("DELETE FROM friendships WHERE "
                  "(user1_id = (SELECT user_id FROM users WHERE name = ?) AND "
                  " user2_id = (SELECT user_id FROM users WHERE name = ?)) OR "
                  "(user1_id = (SELECT user_id FROM users WHERE name = ?) AND "
                  " user2_id = (SELECT user_id FROM users WHERE name = ?))");
    query.addBindValue(QString::fromStdString(a));
    query.addBindValue(QString::fromStdString(b));
    query.addBindValue(QString::fromStdString(b));
    query.addBindValue(QString::fromStdString(a));
    execute(query);
}

void Database::deleteUser(const std::string& name) {
    QSqlDatabase db = QSqlDatabase::database(connectionName);

    // 1) their friendships first (we still need the user row to find the id) ...
    QSqlQuery friendships(db);
    friendships.prepare("DELETE FROM friendships WHERE "
                        "user1_id = (SELECT user_id FROM users WHERE name = ?) OR "
                        "user2_id = (SELECT user_id FROM users WHERE name = ?)");
    friendships.addBindValue(QString::fromStdString(name));
    friendships.addBindValue(QString::fromStdString(name));
    execute(friendships);

    // 2) ... then the user.
    QSqlQuery user(db);
    user.prepare("DELETE FROM users WHERE name = ?");
    user.addBindValue(QString::fromStdString(name));
    execute(user);
}

void Database::clearAll() {
    QSqlDatabase db = QSqlDatabase::database(connectionName);

    QSqlQuery friendships(db);
    friendships.prepare("DELETE FROM friendships");
    execute(friendships);

    QSqlQuery users(db);
    users.prepare("DELETE FROM users");
    execute(users);
}

// ===========================================================================
// RETRIEVE
// ===========================================================================

void Database::loadInto(Graph& graph) {
    QSqlDatabase db = QSqlDatabase::database(connectionName);

    // 1) Load every user.
    QSqlQuery users(db);
    users.prepare("SELECT name FROM users");
    execute(users);
    while (users.next()) {
        graph.addUser(users.value(0).toString().toStdString());
    }

    // 2) Load every friendship (turn the two ids back into names).
    QSqlQuery friendships(db);
    friendships.prepare("SELECT a.name, b.name FROM friendships f "
                        "JOIN users a ON a.user_id = f.user1_id "
                        "JOIN users b ON b.user_id = f.user2_id");
    execute(friendships);
    while (friendships.next()) {
        graph.addFriendship(friendships.value(0).toString().toStdString(),
                            friendships.value(1).toString().toStdString());
    }
}
