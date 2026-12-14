# Alternative to CMake: open this file in Qt Creator (qmake projects).
QT += widgets sql
CONFIG += c++17
TARGET = FriendSuggestionSystem

# Only main.cpp is compiled: it includes the .cpp files in the "code" folder.
SOURCES += main.cpp
HEADERS += code/graph/Graph.h \
           code/database/Database.h \
           code/gui/MainWindow.h \
           code/gui/GraphView.h \
           code/gui/Theme.h \
           code/gui/Settings.h \
           code/gui/Helpers.h \
           code/gui/SampleData.h
RESOURCES += resources/resources.qrc
