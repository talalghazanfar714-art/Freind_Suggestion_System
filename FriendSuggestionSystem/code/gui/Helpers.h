// Helpers.h
//
// Two tiny helpers. The graph uses std::string, Qt widgets use QString,
// so we convert between them in one place.

#pragma once

#include <QString>

#include <string>

// std::string -> QString
inline QString toQString(const std::string& text) {
    return QString::fromStdString(text);
}

// std::string -> bold text for labels (safe even if the name contains < or >)
inline QString htmlBold(const std::string& text) {
    return "<b>" + QString::fromStdString(text).toHtmlEscaped() + "</b>";
}
