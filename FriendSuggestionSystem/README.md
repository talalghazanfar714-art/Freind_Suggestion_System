# Friend Suggestion System

A mini social network written in **C++ (Qt 6)**.
Users and friendships are stored in a **SQLite database**, kept in a **graph** (adjacency list),
and **BFS** (breadth-first search) finds "People you may know" and the shortest chain between two users.

**Group:** TALAL & MUSTAFA  |  **Subject:** Data Structures and Algorithms  |  **Teacher:** Ms. Sahrish Khan
**University:** The University of Lahore

Colour theme: black, gold and off-white. See `FEATURES.md` for the feature list and "where do I change X?".

---

## 1. What you need

| Tool | Version |
|------|---------|
| Qt 6 (Widgets + SQL modules) | 6.2 or newer |
| A C++17 compiler | g++, MinGW (comes with Qt) or MSVC |
| CMake (only for the CMake way) | 3.16 or newer |

SQLite needs no separate install: it is built into Qt (the `QSQLITE` driver).

## 2. Install

**Windows**
1. Download the *Qt Online Installer* from https://www.qt.io/download-open-source and run it.
2. Select **Qt 6.x -> MinGW 64-bit** (this also installs the compiler), and under *Developer and Designer Tools* keep **Qt Creator**, **CMake** and **MinGW**.

**Ubuntu / Debian Linux**
```
sudo apt install build-essential cmake qt6-base-dev libqt6sql6-sqlite
```

**macOS**
```
brew install qt cmake
```

## 3. Run it (easiest way: Qt Creator)

1. Open **Qt Creator** -> *File -> Open File or Project* -> choose `CMakeLists.txt` in this folder
   (or `FriendSuggestionSystem.pro` if you prefer qmake).
2. Click **Configure Project** (the default kit is fine).
3. Press the green **Run** button (Ctrl+R).

The window opens with 12 sample people already loaded from `database/social.db`.

## 4. Run it from the command line

```
cd FriendSuggestionSystem
cmake -S . -B build
cmake --build build
./build/FriendSuggestionSystem          (Windows: build\FriendSuggestionSystem.exe)
```
If CMake cannot find Qt, add `-DCMAKE_PREFIX_PATH=<path to Qt>` (for example `C:/Qt/6.8.0/mingw_64`).

Without CMake (Linux/macOS), one single compile command works too:
```
g++ -std=c++17 -fPIC main.cpp -o FriendSuggestionSystem $(pkg-config --cflags --libs Qt6Widgets Qt6Sql)
```
(The logo needs the resource file; with CMake or Qt Creator it is included automatically.)

## 5. How to use the program

1. **Add a user** - type a name, press Enter.
2. **Choose two users** - pick them in the two drop-down boxes, then:
   *Make them friends*, *Find path* (shortest chain of friends) or *Mutual* (friends in common).
3. Click a user (in the list or in the drawing): the right side shows their **friends** and **People you may know**.
4. Select a person in the suggestion table and press **Add selected person as friend** (or double-click the row).
5. Right-hand tabs: **Suggestions**, **Top** (most friends), **Groups** (separate connected groups) and **Log** (what you did).
   **Export to CSV file** saves users and friendships for Excel.
6. Shortcuts: Ctrl+N new user, Ctrl+F search, Ctrl+E export, Delete key removes the selected user.
7. **Delete selected user**, **Remove selected friend**, **Clear all data**, **Load sample data** are in the panels.

Everything is saved at once in `database/social.db`, so the data is still there next time.

## 6. The database

- File: `database/social.db` (delivered with sample data). Tables are described in `database/schema.sql`.
- Open it with *DB Browser for SQLite* (free) to look at the rows.
- **Reset to empty:** press *Clear all data*, or delete `social.db` (it is created again, empty, at the next start).
- **Get the sample data back:** press *Load sample data*.

## 7. Folder structure

```
FriendSuggestionSystem/
|-- main.cpp               the ONLY code file here: starts the program
|-- CMakeLists.txt         build file (CMake)
|-- FriendSuggestionSystem.pro   build file (qmake)
|-- README.md              this guide
|-- FEATURES.md            feature checklist and "where to change what"
|-- code/
|   |-- graph/             Graph.h, Graph.cpp           data structure + BFS
|   |-- database/          Database.h, Database.cpp     SQLite save / load
|   `-- gui/               window, drawing, colours, settings, sample data
|-- database/              social.db, schema.sql
|-- resources/             logo and arrow images
`-- screenshots/
```
`main.cpp` includes the `.cpp` files of the `code` folder, so you only ever compile `main.cpp`.

## 8. Troubleshooting

| Problem | Solution |
|---------|----------|
| `Driver not loaded` / `QSQLITE` error | Linux: `sudo apt install libqt6sql6-sqlite`. Windows: use the Qt installer kit (it includes it). |
| CMake: `Could not find Qt6` | Add `-DCMAKE_PREFIX_PATH=<Qt folder>` or open the project with Qt Creator. |
| Windows: program says a `.dll` is missing | Run it from Qt Creator, or use Qt's `windeployqt` tool on the .exe. |
| Data not saved / wrong folder | The program looks for the folder that contains `database/schema.sql`; do not delete that file. |
