// SampleData.h
//
// The example network used by the "Load sample data" button (12 people).
// You can add or remove names and friendships here.
//
//        Talal --- Mustafa --- Ahmed --- Bilal
//          |                     |         |
//         Ali ------- Sara ----- Zara      |
//                       |          |       |
//                    Ayesha     Hina     Usman --- Hamza --- Fatima
//   (Ayesha - Usman, Mustafa - Ayesha, Fatima - Hina are also friends)

#pragma once

namespace SampleData {

inline const char* const users[] = {
    "Ali", "Sara", "Ahmed", "Zara", "Bilal", "Hina",
    "Talal", "Mustafa", "Ayesha", "Usman", "Fatima", "Hamza",
};

inline const char* const friendships[][2] = {
    {"Ali", "Sara"},      {"Ali", "Ahmed"},     {"Sara", "Zara"},
    {"Ahmed", "Zara"},    {"Ahmed", "Bilal"},   {"Zara", "Hina"},
    {"Talal", "Mustafa"}, {"Talal", "Ali"},     {"Mustafa", "Ahmed"},
    {"Mustafa", "Ayesha"},{"Ayesha", "Usman"},  {"Usman", "Hamza"},
    {"Hamza", "Fatima"},  {"Fatima", "Hina"},   {"Bilal", "Usman"},
    {"Sara", "Ayesha"},
};

// The user who is selected after loading the sample data.
inline const char* const firstUser = "Ali";

}  // namespace SampleData
