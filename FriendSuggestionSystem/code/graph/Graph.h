// Graph.h
//
// THE DATA STRUCTURE OF THE PROJECT: a Graph.
//     vertex = a user          edge = a friendship
//
// It is stored as an ADJACENCY LIST: every user keeps a list of their friends.
//
//     Ali   : Sara, Ahmed
//     Sara  : Ali, Zara
//     Ahmed : Ali, Zara, Bilal
//     ...
//
// This file is plain C++ (no Qt, no database), so it is easy to read and explain.

#pragma once

#include <map>
#include <string>
#include <utility>
#include <vector>

class Graph {
public:
    // ---------- Building the graph (each returns true if it worked) ----------
    bool addUser(const std::string& name);
    bool removeUser(const std::string& name);       // also removes all of their friendships
    bool addFriendship(const std::string& a, const std::string& b);
    bool removeFriendship(const std::string& a, const std::string& b);
    void clear();                                   // remove everything

    // ---------- Asking questions ----------
    bool hasUser(const std::string& name) const;
    bool areFriends(const std::string& a, const std::string& b) const;
    std::vector<std::string> getUsers() const;                         // A-Z
    std::vector<std::string> getFriends(const std::string& name) const;
    int userCount() const;
    int friendshipCount() const;

    // ---------- Algorithms ----------
    // "People you may know": friends of friends, with the number of mutual
    // friends, sorted from the most mutual friends to the fewest. (BFS)
    std::vector<std::pair<std::string, int>> suggestFriends(const std::string& name) const;

    // The shortest chain of friends from one user to another. (BFS)
    // Empty list = not connected. Example: {"Ali", "Sara", "Zara", "Hina"}
    std::vector<std::string> shortestPath(const std::string& from, const std::string& to) const;

    // Friends that two users have in common (A-Z).
    std::vector<std::string> mutualFriends(const std::string& a, const std::string& b) const;

    // The users with the most friends: {name, number of friends}, best first.
    std::vector<std::pair<std::string, int>> topConnected(int count) const;

    // Algorithm 5: separate groups of people who are connected to each other (BFS).
    // Biggest group first. Someone with no friends is a group of one.
    std::vector<std::vector<std::string>> communities() const;

private:
    // user name -> list of that user's friends
    std::map<std::string, std::vector<std::string>> friendsOf;
};
