cmake_minimum_required(VERSION 3.16)
project(FriendSuggestionSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTORCC ON)          # turns resources/resources.qrc (logo, arrow) into code

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

# Only main.cpp is compiled: it includes the .cpp files in the "code" folder.
add_executable(FriendSuggestionSystem
    main.cpp
    code/graph/Graph.h
    code/database/Database.h
    code/gui/MainWindow.h
    code/gui/GraphView.h
    code/gui/Theme.h
    code/gui/Settings.h
    code/gui/Helpers.h
    code/gui/SampleData.h
    resources/resources.qrc
)
target_link_libraries(FriendSuggestionSystem PRIVATE Qt6::Widgets Qt6::Sql)

if(WIN32)
    set_target_properties(FriendSuggestionSystem PROPERTIES WIN32_EXECUTABLE ON)   # no black console window
endif()
