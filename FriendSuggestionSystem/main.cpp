// main.cpp  -  the only code file in the project folder.
//
// It does three things:
//   1. finds the database file (database/social.db inside the project),
//   2. loads the saved users and friendships from it into the Graph,
//   3. opens the window.
//
// All other code lives in the "code" folder. It is included below, so the whole
// program is built from this one file ("one main file, many code files").

#include <QApplication>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>

#include <exception>

// --- the code files, grouped by job ---
#include "code/graph/Graph.cpp"            // the data structure + BFS algorithms
#include "code/database/Database.cpp"      // SQLite: save and load
#include "code/gui/Theme.cpp"              // black + gold colors
#include "code/gui/GraphView.cpp"          // the network drawing
#include "code/gui/MainWindow_build.cpp"   // window: widgets
#include "code/gui/MainWindow_actions.cpp" // window: button actions
#include "code/gui/MainWindow_refresh.cpp" // window: updating the screen

// The project folder is the one that contains "database/schema.sql".
// We look near the source file and near the program, so it works from Qt Creator,
// from the command line, and from a build folder.
static QString findDatabaseFile() {
    QStringList folders;
    folders << QFileInfo(__FILE__).absolutePath();
    QDir dir(QApplication::applicationDirPath());
    do {
        folders << dir.absolutePath();
    } while (dir.cdUp());
    folders << QDir::currentPath();

    for (const QString& folder : folders) {
        if (QFileInfo::exists(folder + "/database/schema.sql")) {
            return folder + "/database/social.db";
        }
    }
    return QApplication::applicationDirPath() + "/social.db";     // last resort
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    try {
        Graph graph;
        Database database(findDatabaseFile());
        database.loadInto(graph);

        MainWindow window(graph, database);
        window.show();
        return app.exec();
    } catch (const std::exception& error) {
        QMessageBox::critical(nullptr, "Friend Suggestion System", QString("Could not start:\n") + error.what());
        return 1;
    }
}
