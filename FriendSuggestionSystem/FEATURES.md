# Features and Summary

Project: **Friend Suggestion System**  |  TALAL & MUSTAFA  |  Data Structures and Algorithms  |  Ms. Sahrish Khan

## 1. Assignment requirements

| Requirement | Where it is |
|-------------|-------------|
| Data structure | **Graph** (non-linear), adjacency list `map<string, vector<string>>` - `code/graph/Graph.cpp` |
| Algorithm | **BFS** with a `queue`: suggestions, shortest path and groups - `Graph.cpp` |
| Front end | Qt window, black + gold theme - `code/gui/` |
| Back end + database | **SQLite** through Qt SQL - `code/database/Database.cpp`, file `database/social.db` |
| Store | every add / delete is written to the database immediately |
| Retrieve | at start `loadInto()` reads the database into the graph |
| Display | graph drawing, lists, suggestion table, statistics |

## 2. Feature checklist (tick while testing)

- [ ] Add a user (Enter or button); empty, too long (over 20 letters) and duplicate names (any upper/lower case) are refused
- [ ] Delete a user (asks for confirmation, removes their friendships too)
- [ ] Make two users friends; same user twice / already friends are refused
- [ ] Remove a friendship (Friends list -> select -> *Remove selected friend*)
- [ ] **People you may know**: friends of friends, most mutual friends first, with the names they are "through"
- [ ] Add a suggested person with one click or double-click
- [ ] **Find path**: shortest chain of friends, highlighted in the drawing (BFS)
- [ ] **Mutual**: friends that two users have in common
- [ ] **Top** tab: users with the most friends
- [ ] **Groups** tab: separate groups of connected people, user count without friends, average friends (BFS, connected components)
- [ ] **Log** tab: every action of this session with the time
- [ ] **Export to CSV file** (or Ctrl+E): users and friendships for Excel
- [ ] Shortcuts: Ctrl+N (new user), Ctrl+F (search), Ctrl+E (export), Delete key (delete selected user)
- [ ] Search box filters the user list
- [ ] Double-click a friend to jump to that friend
- [ ] Click a circle in the drawing to select a user
- [ ] Header shows number of users, friendships and the most connected user
- [ ] Load sample data / Clear all data (asks for confirmation)
- [ ] Close and reopen the program: all data is still there

## 3. Demo script for the teacher (about 3 minutes)

1. Start the program. 12 people are loaded from the database. Say: "The data comes from SQLite."
2. Click **Ali**: friends are Ahmed, Sara, Talal. Suggestions: **Mustafa (2: Ahmed, Talal)**, Zara (2), Ayesha (1), Bilal (1).
   Say: "BFS goes to Ali's friends, then to their friends, and counts the mutual friends."
3. Choose Ali and Fatima -> **Find path**: Ali -> Sara -> Zara -> Hina -> Fatima (4 steps), shown in the drawing.
4. Choose Ali and Zara -> **Mutual**: Ahmed, Sara.
5. Open the **Groups** tab (1 group of 12), then add a user with no friends: a second group appears. Open **Log** to show the history.
6. Select Mustafa in the suggestion table -> *Add selected person as friend*. Ali's suggestions change.
7. Close the program, open it again: the new friendship is still there.

## 4. If the teacher asks you to change something

| Change | File | What to edit |
|--------|------|--------------|
| Title, authors, subject, names in the header | `code/gui/Settings.h` | the texts at the top |
| How many people "Top connected" shows | `code/gui/Settings.h` | `topConnectedCount` |
| Maximum name length | `code/gui/Settings.h` | `maxNameLength` |
| Colours (e.g. gold -> blue) | `code/gui/Theme.h` | the hex values (`gold`, `goldLight`, `background` ...) |
| Fonts, button shapes, spacing | `code/gui/Theme.cpp` | the style sheet text |
| Sample people and friendships | `code/gui/SampleData.h` | the two lists |
| Suggestion rule (e.g. also friends of friends of friends) | `code/graph/Graph.cpp` | `suggestFriends` |
| Groups algorithm | `code/graph/Graph.cpp` | `communities` |
| CSV file format | `code/gui/MainWindow_actions.cpp` | `writeCsv` |
| Keyboard shortcuts | `code/gui/MainWindow_build.cpp` | `addShortcuts` |
| Shortest path algorithm | `code/graph/Graph.cpp` | `shortestPath` |
| New button | `code/gui/MainWindow_build.cpp` (create it) + `MainWindow_actions.cpp` (what it does) + `MainWindow.h` (declare) | copy the "Mutual" button as a model |
| New database column or table | `code/database/Database.cpp` and `database/schema.sql` | the `CREATE TABLE` text |
| Drawing: node size, line colours, legend | `code/gui/GraphView.cpp` | the draw functions |
| Logo | `resources/logo.png` | replace the file |
| Where the database file is stored | `main.cpp` | `findDatabaseFile()` |

## 5. How the code is organised

```
main.cpp                    starts the program, finds the database
 |- Graph      (graph/)     users + friendships in memory, BFS algorithms
 |- Database   (database/)  saves and loads the same data in SQLite
 `- MainWindow (gui/)       build  = widgets   |  actions = button clicks
                            refresh = update the screen
```
Rule: every change goes **Window -> Database (save) -> Graph (memory) -> refresh the screen**.
The Graph class knows nothing about Qt or SQL, so it is easy to explain on its own.

## 6. Tested

Compiled without warnings (`-Wall -Wextra -Wpedantic`) with Qt 6.8 on Linux, both with CMake and qmake.
An automatic test clicked the buttons, checked the suggestion table, path, mutual friends, name checks,
search and that the changes reach the database file. Not tested on Windows or macOS.
