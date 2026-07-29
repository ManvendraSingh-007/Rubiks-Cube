#pragma once
#include <cstdint>
#include <string>

namespace cube {

// inline -> prevent ODR (one definition rule)
// Tells the linker that this function can be present in multiple compiled file
// all are same so just pick a single definition

// =============================================================
// Basic cube dimensions

inline constexpr int FACE = 6;
inline constexpr int ROW = 3;
inline constexpr int COLUMN = 3;
inline constexpr int STICKERS = FACE * ROW * COLUMN; // 54

// =============================================================
// Color definition (fixed mapping)

enum class Color : uint8_t {
  White = 0,  // Up
  Red = 1,    // Right
  Green = 2,  // Front
  Yellow = 3, // Down
  Orange = 4, // Left
  Blue = 5    // Back
};

// color symbols (for display)
inline const char colorName(Color c) {
  switch (c) {
  case Color::White:
    return 'W';
  case Color::Red:
    return 'R';
  case Color::Green:
    return 'G';
  case Color::Yellow:
    return 'Y';
  case Color::Orange:
    return 'O';
  case Color::Blue:
    return 'B';
  default:
    return '?';
  }
}

// =============================================================
// Face identifiers (orientation reference)

enum class Face : uint8_t {
  U = 0, // Up (White)
  R = 1, // Right (Red)
  F = 2, // Front (Green)
  D = 3, // Down (Yellow)
  L = 4, // Left (Orange)
  B = 5  // Back (Blue)
};

// Helper to get face name as a string
inline const char faceName(Face f) {
  switch (f) {
  case Face::U:
    return 'U';
  case Face::R:
    return 'R';
  case Face::F:
    return 'F';
  case Face::D:
    return 'D';
  case Face::L:
    return 'L';
  case Face::B:
    return 'B';
  default:
    return '?';
  }
}

// =============================================================
// Turn direction (for moves)

enum class Turn : uint8_t {
  CW = 0,    // Clockwise (90°)
  CCW = 1,   // Counter-clockwise (90°)
  Double = 2 // 180° turn
};

//  convert Turn to symbol (for printing)
inline const char turnName(Turn t) {
  switch (t) {
  case Turn::CW:
    return '\0';
  case Turn::CCW:
    return '\'';
  case Turn::Double:
    return '2';
  default:
    return '?';
  }
}

// =============================================================
// Utility structs

// Represents a move like (R, CW) or (U, CCW)
struct Move {
  Face face;
  Turn turn;
};

// Converts Move to a readable string like "R", "U'", "F2"
inline std::string moveToString(const Move &m) {
  if (turnName(m.turn) == '\0') {
    return (std::string(1, faceName(m.face)));
  } else {
    return (std::string(1, faceName(m.face)) +
            std::string(1, turnName(m.turn)));
  }
}

// =============================================================
// Index helpers

// Returns sticker index in 1D array for a given face,row,col
inline constexpr uint8_t idx(Face f, int row, int col) {
  uint8_t i = static_cast<uint8_t>(f) * 9 + row * 3 + col;
  return i;
}

} // namespace cube
