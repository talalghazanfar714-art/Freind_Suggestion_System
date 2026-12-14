// Database.h
//
// Saves users and friendships in a SQLite file, and loads them back.
// It uses Qt's built-in SQL module, so installing Qt is all you need.
//
// The two tables (the same text is in  database/schema.sql):
//
//     users(user_id INTEGER PRIMARY KEY, name TEXT UNIQUE)
//     friendships(user1_id INT, user2_id INT, PRIMARY KEY(user1_id, user2_id))

#pragma once

#include <QString>

#include <string>

#include "../graph/Graph.h"

class Database {
public:
    explicit Database(const QString& fileName);   // opens the file, creates the tables
    ~Database();                                  // closes the file

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    // ---- STORE ----
    void saveUser(const std::string& name);
    void saveFriendship(const std::string& a, const std::string& b);

    // ---- DELETE ----
    void deleteUser(const std::string& name);                       // and their friendships
    void deleteFriendship(const std::string& a, const std::string& b);
    void clearAll();                                                // everything

    // ---- RETRIEVE ----
    void loadInto(Graph& graph);                  // reads everything into the graph

private:
    QString connectionName = "friend_suggestion_db";
};
