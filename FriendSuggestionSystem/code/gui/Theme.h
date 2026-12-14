// Theme.h
//
// THE COLORS OF THE WHOLE PROGRAM: black, gold and off-white.
// Change a color here, rebuild, and every window, button and the drawing
// of the graph change with it.

#pragma once

#include <QString>

namespace Theme {

// ---- Backgrounds (blacks) ----
inline const char* const background = "#0B0B0D";   // the window
inline const char* const panel      = "#141418";   // cards / boxes
inline const char* const panelAlt   = "#1C1A12";   // slightly warm black (result bar, headers)
inline const char* const input      = "#0F0F12";   // text boxes and lists
inline const char* const border     = "#3A3322";   // thin lines around boxes

// ---- Golds ----
inline const char* const gold       = "#D4AF37";   // main accent
inline const char* const goldLight  = "#EFD27A";   // hover / highlights
inline const char* const goldDark   = "#8C7222";   // pressed / quiet lines

// ---- Off-white text ----
inline const char* const text       = "#F3EEDF";   // main text
inline const char* const textMuted  = "#A59E8A";   // hints and small print
inline const char* const dark       = "#111111";   // text on gold buttons

// ---- Messages ----
inline const char* const danger     = "#FF8F7E";   // errors, delete buttons

// ---- Colors used when drawing the graph ----
inline const char* const nodeOther  = "#4A4A54";   // users that are not related to the selected user
inline const char* const edgeNormal = "#34343C";   // ordinary friendship lines
inline const char* const pathColor  = "#FFF6D8";   // the "Connection path" line

// The full style sheet (the look of every widget). See Theme.cpp.
QString styleSheet();

}  // namespace Theme
