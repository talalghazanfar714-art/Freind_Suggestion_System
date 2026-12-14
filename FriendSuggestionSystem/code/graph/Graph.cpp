// Graph.cpp

#include "Graph.h"

#include <algorithm>
#include <queue>

// ===========================================================================
// Building the graph
// ===========================================================================

bool Graph::addUser(const std::string& name) {
    if (name.empty() || hasUser(name)) {
        return false;                      // empty or already exists
    }
    friendsOf[name] = {};                  // new user with no friends yet
    return true;
}

bool Graph::removeUser(const std::string& name) {
    if (!hasUser(name)) {
        return false;
    }
    // First remove this user from each friend's list, then remove the user.
    for (const std::string& f : friendsOf[name]) {
        std::vector<std::string>& list = friendsOf[f];
        list.erase(std::remove(list.begin(), list.end(), name), list.end());
    }
    friendsOf.erase(name);
    return true;
}

bool Graph::addFriendship(const std::string& a, const std::string& b) {
    if (a == b) {
        return false;                      // nobody can befriend themselves
    }
    if (!hasUser(a) || !hasUser(b)) {
        return false;                      // both users must exist
    }
    if (areFriends(a, b)) {
        return false;                      // already friends
    }

    // Friendship works both ways, so we add the edge in both lists.
    friendsOf[a].push_back(b);
    friendsOf[b].push_back(a);
    return true;
}

bool Graph::removeFriendship(const std::string& a, const std::string& b) {
    if (!areFriends(a, b)) {
        return false;
    }
    // The edge is stored in both lists, so remove it from both.
    std::vector<std::string>& listA = friendsOf[a];
    listA.erase(std::remove(listA.begin(), listA.end(), b), listA.end());
    std::vector<std::string>& listB = friendsOf[b];
    listB.erase(std::remove(listB.begin(), listB.end(), a), listB.end());
    return true;
}

void Graph::clear() {
    friendsOf.clear();
}

// ===========================================================================
// Asking questions
// ===========================================================================

bool Graph::hasUser(const std::string& name) const {
    return friendsOf.count(name) > 0;
}

bool Graph::areFriends(const std::string& a, const std::string& b) const {
    auto it = friendsOf.find(a);
    if (it == friendsOf.end()) {
        return false;
    }
    const std::vector<std::string>& list = it->second;
    return std::find(list.begin(), list.end(), b) != list.end();
}

std::vector<std::string> Graph::getUsers() const {
    std::vector<std::string> users;
    for (const auto& entry : friendsOf) {
        users.push_back(entry.first);      // a std::map keeps its keys in A-Z order
    }
    return users;
}

std::vector<std::string> Graph::getFriends(const std::string& name) const {
    auto it = friendsOf.find(name);
    if (it == friendsOf.end()) {
        return {};
    }
    return it->second;
}

int Graph::userCount() const {
    return static_cast<int>(friendsOf.size());
}

int Graph::friendshipCount() const {
    int total = 0;
    for (const auto& entry : friendsOf) {
        total += static_cast<int>(entry.second.size());
    }
    return total / 2;                      // every friendship is stored twice
}

// ===========================================================================
// Algorithm 1: People you may know  (Breadth-First Search)
//
// BFS visits the graph in rings:
//   distance 0 = the user, distance 1 = friends, distance 2 = friends of friends.
// A queue keeps track of who we still have to visit.
// ===========================================================================
std::vector<std::pair<std::string, int>> Graph::suggestFriends(const std::string& name) const {
    std::vector<std::pair<std::string, int>> result;
    if (!hasUser(name)) {
        return result;
    }

    // Step 1: BFS from the user, going out two rings only.
    std::map<std::string, int> distance;   // person -> ring number
    std::queue<std::string> toVisit;

    distance[name] = 0;
    toVisit.push(name);

    while (!toVisit.empty()) {
        std::string current = toVisit.front();
        toVisit.pop();

        if (distance[current] == 2) {
            continue;                      // do not go beyond friends of friends
        }
        for (const std::string& f : friendsOf.at(current)) {
            if (distance.count(f) == 0) {  // not visited yet
                distance[f] = distance[current] + 1;
                toVisit.push(f);
            }
        }
    }

    // Step 2: everyone in ring 2 is a suggestion.
    // Their mutual friends = how many of their friends are in ring 1.
    for (const auto& entry : distance) {
        if (entry.second != 2) {
            continue;
        }
        int mutual = 0;
        for (const std::string& f : friendsOf.at(entry.first)) {
            if (distance.count(f) > 0 && distance[f] == 1) {
                mutual++;
            }
        }
        result.push_back({entry.first, mutual});
    }

    // Step 3: most mutual friends first (names in A-Z order when tied).
    std::sort(result.begin(), result.end(),
              [](const std::pair<std::string, int>& x, const std::pair<std::string, int>& y) {
                  if (x.second != y.second) {
                      return x.second > y.second;
                  }
                  return x.first < y.first;
              });
    return result;
}

// ===========================================================================
// Algorithm 2: How are two users connected?  (BFS, shortest path)
//
// BFS reaches every user by the fewest possible steps. For each user we
// remember who we came from, so at the end we can walk backwards from the
// target to the start and read off the path.
// ===========================================================================
std::vector<std::string> Graph::shortestPath(const std::string& from, const std::string& to) const {
    if (!hasUser(from) || !hasUser(to)) {
        return {};
    }
    if (from == to) {
        return {from};
    }

    std::map<std::string, std::string> cameFrom;   // user -> the user we reached them from
    std::queue<std::string> toVisit;
    cameFrom[from] = "";
    toVisit.push(from);

    while (!toVisit.empty()) {
        std::string current = toVisit.front();
        toVisit.pop();

        for (const std::string& f : friendsOf.at(current)) {
            if (cameFrom.count(f) > 0) {
                continue;                          // already reached
            }
            cameFrom[f] = current;
            if (f == to) {
                // Found it: walk back to the start, then reverse.
                std::vector<std::string> path;
                for (std::string step = to; !step.empty(); step = cameFrom[step]) {
                    path.push_back(step);
                }
                std::reverse(path.begin(), path.end());
                return path;
            }
            toVisit.push(f);
        }
    }
    return {};                                     // not connected
}

// ===========================================================================
// Algorithm 3: Mutual friends of two users
// ===========================================================================
std::vector<std::string> Graph::mutualFriends(const std::string& a, const std::string& b) const {
    std::vector<std::string> result;
    if (!hasUser(a) || !hasUser(b)) {
        return result;
    }
    for (const std::string& f : friendsOf.at(a)) {
        if (areFriends(b, f)) {            // a friend of a who is also a friend of b
            result.push_back(f);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

// ===========================================================================
// Algorithm 4: The most connected users (most friends first)
// ===========================================================================
std::vector<std::pair<std::string, int>> Graph::topConnected(int count) const {
    std::vector<std::pair<std::string, int>> list;
    for (const auto& entry : friendsOf) {
        list.push_back({entry.first, static_cast<int>(entry.second.size())});
    }

    std::sort(list.begin(), list.end(),
              [](const std::pair<std::string, int>& x, const std::pair<std::string, int>& y) {
                  if (x.second != y.second) {
                      return x.second > y.second;
                  }
                  return x.first < y.first;
              });

    if (count >= 0 && list.size() > static_cast<size_t>(count)) {
        list.resize(static_cast<size_t>(count));
    }
    return list;
}

// ===========================================================================
// Algorithm 5: Groups (connected components)
// Start a BFS at a user nobody has visited yet: everyone it reaches is one group.
// ===========================================================================
std::vector<std::vector<std::string>> Graph::communities() const {
    std::vector<std::vector<std::string>> groups;
    std::map<std::string, bool> visited;

    for (const auto& entry : friendsOf) {          // users in A-Z order
        if (visited[entry.first]) {
            continue;
        }
        std::vector<std::string> group;
        std::queue<std::string> waiting;
        waiting.push(entry.first);
        visited[entry.first] = true;

        while (!waiting.empty()) {
            std::string current = waiting.front();
            waiting.pop();
            group.push_back(current);
            for (const std::string& next : friendsOf.at(current)) {
                if (!visited[next]) {
                    visited[next] = true;
                    waiting.push(next);
                }
            }
        }
        std::sort(group.begin(), group.end());
        groups.push_back(group);
    }

    std::stable_sort(groups.begin(), groups.end(),
                     [](const std::vector<std::string>& x, const std::vector<std::string>& y) {
                         return x.size() > y.size();
                     });
    return groups;
}
