// Theme.cpp
//
// The "style sheet" is like CSS for Qt: it says how every button, box, list and
// label looks. Names written like @gold@ are replaced by the colors from Theme.h.

#include "Theme.h"

#include <utility>

QString Theme::styleSheet() {
    QString qss = R"(
        /* ---------- Window and header ---------- */
        QMainWindow, QWidget#page   { background: @background@; }
        QWidget                     { color: @text@; font-size: 13px; }
        QToolTip                    { background: @panelAlt@; color: @text@; border: 1px solid @gold@; padding: 4px; }

        QFrame#header               { background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                          stop:0 #000000, stop:1 #1A160A);
                                      border-bottom: 2px solid @gold@; }
        QLabel#title                { color: @gold@; font-family: Georgia, "Times New Roman", serif;
                                      font-size: 27px; font-weight: bold; }
        QLabel#subtitle             { color: @textMuted@; font-size: 12px; }
        QLabel#stats                { color: @text@; font-size: 13px; }

        /* ---------- Labels ---------- */
        QLabel#selectedLabel        { font-size: 17px; padding: 2px 2px 4px 2px; }
        QLabel#hint                 { color: @textMuted@; }
        QLabel#resultLabel          { background: @panelAlt@; border-top: 1px solid @gold@;
                                      color: @text@; padding: 11px 16px; font-size: 13px; }

        /* ---------- Cards and boxes ---------- */
        QGroupBox                   { background: @panel@; border: 1px solid @border@; border-radius: 10px;
                                      margin-top: 10px; padding: 20px 12px 12px 12px; }
        QGroupBox::title            { subcontrol-origin: margin; left: 14px; padding: 0 7px;
                                      color: @gold@; background: @panel@; }
        QFrame#card                 { background: @panel@; border: 1px solid @border@; border-radius: 10px; }
        QFrame#graphCard            { background: @input@; border: 1px solid @border@; }

        /* ---------- Text boxes and drop-down boxes ---------- */
        QLineEdit, QComboBox        { background: @input@; border: 1px solid @border@; border-radius: 6px;
                                      padding: 7px 9px; color: @text@;
                                      selection-background-color: @gold@; selection-color: @dark@; }
        QLineEdit:focus, QComboBox:focus { border: 1px solid @gold@; }
        QComboBox::drop-down        { border: none; width: 28px; }
        QComboBox::down-arrow       { image: url(:/arrow_down.png); width: 14px; height: 9px; }
        QComboBox QAbstractItemView { background: @panel@; color: @text@; border: 1px solid @goldDark@;
                                      selection-background-color: @gold@; selection-color: @dark@; outline: 0; }

        /* ---------- Buttons: gold (main), outlined gold (secondary), red outline (danger) ---------- */
        QPushButton                 { background: @gold@; color: @dark@; border: none; border-radius: 6px;
                                      padding: 9px 14px; font-weight: bold; }
        QPushButton:hover           { background: @goldLight@; }
        QPushButton:pressed         { background: @goldDark@; }
        QPushButton:disabled        { background: #26262B; color: #6E6A5C; }

        QPushButton[variant="secondary"]          { background: transparent; color: @gold@;
                                                    border: 1px solid @goldDark@; }
        QPushButton[variant="secondary"]:hover    { background: #221E10; border-color: @gold@; }
        QPushButton[variant="secondary"]:pressed  { background: #2C2610; }
        QPushButton[variant="secondary"]:disabled { background: transparent; color: #5E5A4C; border-color: #2E2B22; }

        QPushButton[variant="danger"]             { background: transparent; color: @danger@;
                                                    border: 1px solid #6B3A33; }
        QPushButton[variant="danger"]:hover       { background: #2A1613; border-color: @danger@; }
        QPushButton[variant="danger"]:disabled    { background: transparent; color: #5E4A47; border-color: #2E2422; }

        /* ---------- Lists and the table ---------- */
        QListWidget, QTableWidget   { background: @input@; border: 1px solid @border@; border-radius: 6px;
                                      alternate-background-color: #15151A; color: @text@;
                                      gridline-color: transparent; outline: 0; }
        QListWidget                 { padding: 2px 6px; }
        QListWidget::item           { padding: 5px 0px; }
        QListWidget::item:hover:!selected { background: #1D1A10; }
        QListWidget::item:selected, QTableWidget::item:selected { background: @gold@; color: @dark@; }
        QHeaderView::section        { background: #1E1A0E; color: @gold@; border: none;
                                      border-bottom: 1px solid @goldDark@; padding: 6px; font-weight: bold; }

        /* ---------- Tabs ---------- */
        QTabWidget::pane            { border: none; background: transparent; }
        QTabBar::tab                { background: transparent; color: @textMuted@; padding: 8px 14px;
                                      border: none; border-bottom: 2px solid transparent; margin-right: 4px;
                                      font-weight: bold; }
        QTabBar::tab:selected       { color: @gold@; border-bottom: 2px solid @gold@; }
        QTabBar::tab:hover:!selected { color: @text@; }

        /* ---------- Scroll bars ---------- */
        QScrollBar:vertical         { background: transparent; width: 10px; margin: 2px; }
        QScrollBar::handle:vertical { background: @goldDark@; border-radius: 4px; min-height: 24px; }
        QScrollBar::handle:vertical:hover { background: @gold@; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
        QScrollBar:horizontal       { background: transparent; height: 10px; margin: 2px; }
        QScrollBar::handle:horizontal { background: @goldDark@; border-radius: 4px; min-width: 24px; }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0; }

        /* ---------- Status bar and pop-up questions ---------- */
        QStatusBar                  { background: @background@; border-top: 1px solid @border@; }
        QMessageBox                 { background: @panel@; }
    )";

    // Replace every @name@ with its color from Theme.h
    const std::pair<const char*, const char*> colors[] = {
        {"@background@", background}, {"@panelAlt@", panelAlt}, {"@panel@", panel},
        {"@input@", input},           {"@border@", border},
        {"@goldLight@", goldLight},   {"@goldDark@", goldDark}, {"@gold@", gold},
        {"@textMuted@", textMuted},   {"@text@", text},         {"@dark@", dark},
        {"@danger@", danger},
    };
    for (const auto& c : colors) {
        qss.replace(c.first, c.second);
    }
    return qss;
}
