// Settings.h
//
// THE TEXTS AND NUMBERS YOU ARE MOST LIKELY TO CHANGE.
// Change a value here and rebuild: no other file needs to be touched.

#pragma once

#include <QString>

namespace Settings {

// Shown in the title bar of the window and in the black header bar
inline const QString appTitle   = "Friend Suggestion System";
inline const QString subtitle   = "Graph + BFS in C++  |  SQLite  |  Qt";
inline const QString authors    = "TALAL & MUSTAFA";
inline const QString university = "The University of Lahore";
inline const QString subject    = "Data Structures and Algorithms";

// How many users the "Top connected" tab shows
inline constexpr int topConnectedCount = 5;

// The longest name a user can have
inline constexpr int maxNameLength = 20;

}  // namespace Settings
