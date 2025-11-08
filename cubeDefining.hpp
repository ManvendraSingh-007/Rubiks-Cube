#pragma once
#include <string>

namespace cube
{

    // =============================================================
    // Basic cube dimensions

    constexpr int FACE = 6;
    constexpr int ROW = 3;
    constexpr int COLUMN = 3;
    constexpr int STICKERS = FACE * ROW * COLUMN; // 54

    // =============================================================
    // Color definition (fixed mapping)

    enum class Color : int
    {
        White = 0,  // Up
        Red = 1,    // Right
        Green = 2,  // Front
        Yellow = 3, // Down
        Orange = 4, // Left
        Blue = 5    // Back
    };

    // Optional: color symbols (for display)
    inline const char *colorName(Color c)
    {
        switch (c)
        {
        case Color::White:
            return "W";
        case Color::Red:
            return "R";
        case Color::Green:
            return "G";
        case Color::Yellow:
            return "Y";
        case Color::Orange:
            return "O";
        case Color::Blue:
            return "B";
        default:
            return "?";
        }
    }

    // =============================================================
    // Face identifiers (orientation reference)
    // Matches Color order and Singmaster notation

    enum class Face : int
    {
        U = 0, // Up (White)
        R = 1, // Right (Red)
        F = 2, // Front (Green)
        D = 3, // Down (Yellow)
        L = 4, // Left (Orange)
        B = 5  // Back (Blue)
    };

    // Helper to get face name as a string
    inline const char *faceName(Face f)
    {
        switch (f)
        {
        case Face::U:
            return "UP";
        case Face::R:
            return "RIGHT";
        case Face::F:
            return "FRONT";
        case Face::D:
            return "DOWN";  
        case Face::L:
            return "LEFT";
        case Face::B:
            return "BACK";
        default:
            return "?";
        }
    }

    // =============================================================
    // Turn direction (for moves)

    enum class Turn : int
    {
        CW = 0,    // Clockwise (90°)
        CCW = 1,   // Counter-clockwise (90°)
        Double = 2 // 180° turn
    };

    // Helper: convert Turn to symbol (for printing)
    inline const char *turnName(Turn t)
    {
        switch (t)
        {
        case Turn::CW:
            return "";
        case Turn::CCW:
            return "'";
        case Turn::Double:
            return "2";
        default:
            return "?";
        }
    }

    // =============================================================
    // Utility structs

    // Represents a move like (R, CW) or (U, CCW)
    struct Move
    {
        Face face;
        Turn turn;
    };

    // Converts Move to a readable string like "R", "U'", "F2"
    inline std::string moveToString(const Move &m)
    {
        return std::string(faceName(m.face)) + turnName(m.turn);
    }

    // =============================================================
    // Index helpers (optional convenience)


    // Returns sticker index in 1D array for a given face,row,col
    inline constexpr int idx(Face f, int row, int col)
    {
        return static_cast<int>(f) * 9 + row * 3 + col;
    }

}