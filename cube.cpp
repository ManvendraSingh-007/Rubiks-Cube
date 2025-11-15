#include <iostream>
#include <vector>
#include <functional>
#include <random>
#include "cube.hpp"

cube::Cube::Cube()
{
    reset();
}

cube::Cube::Cube(std::initializer_list<int> cubeList)
{
    if (cubeList.size() != cubeState.size())
    {
        throw std::invalid_argument("initializer list must contain 54 elements");
    }
    std::copy(cubeList.begin(), cubeList.end(), cubeState.begin());
}

void cube::Cube::reset()
{
    for (int face{}; face < FACE; ++face)
    {
        for (int i{}; i < ROW * COLUMN; ++i)
        {
            cubeState[face * 9 + i] = face;
        }
    }
}

bool cube::Cube::isSolved() const
{
    for (int face{}; face < FACE; ++face)
    {
        for (int i{}; i < ROW * COLUMN; ++i)
        {
            if (!(cubeState[face * 9 + i] == face))
                return false;
        }
    }
    return true;
}

// FACE ROTATION PRIMITIVES - The Core Algorithms

/// Rotate a face 90° clockwise (CW)
/// Maps: [0,1,2,3,4,5,6,7,8] -> [6,3,0,7,4,1,8,5,2]
/// Grid visualization:
///   0 1 2       6 7 8
///   3 4 5  -->  3 4 1
///   6 7 8       0 5 2
void cube::Cube::rotateFaceCW(int face)
{
    const int start{face * 9};
    int tempArray[9];

    for (int i{}; i < ROW * COLUMN; ++i)
    {
        tempArray[i] = cubeState[start + i];
    }

    cubeState[start + 0] = tempArray[6];
    cubeState[start + 1] = tempArray[3];
    cubeState[start + 2] = tempArray[0];
    cubeState[start + 3] = tempArray[7];
    cubeState[start + 4] = tempArray[4];
    cubeState[start + 5] = tempArray[1];
    cubeState[start + 6] = tempArray[8];
    cubeState[start + 7] = tempArray[5];
    cubeState[start + 8] = tempArray[2];
}

/// Rotate a face 90° counter clockwise (CCW)
/// Maps: [0,1,2,3,4,5,6,7,8] -> [2,5,8,1,4,7,0,3,6]
/// Grid visualization:
///   0 1 2       2 5 8
///   3 4 5  -->  1 4 7
///   6 7 8       0 3 6
void cube::Cube::rotateFaceCCW(int face)
{
    const int start{face * 9};
    int tempArray[9];

    for (int i{}; i < ROW * COLUMN; ++i)
    {
        tempArray[i] = cubeState[start + i];
    }

    cubeState[start + 0] = tempArray[2];
    cubeState[start + 1] = tempArray[5];
    cubeState[start + 2] = tempArray[8];
    cubeState[start + 3] = tempArray[1];
    cubeState[start + 4] = tempArray[4];
    cubeState[start + 5] = tempArray[7];
    cubeState[start + 6] = tempArray[0];
    cubeState[start + 7] = tempArray[3];
    cubeState[start + 8] = tempArray[6];
}

/// Rotate a face 180° clockwise (180)
/// Maps: [0,1,2,3,4,5,6,7,8] -> [8,7,6,5,4,3,2,1,0]
/// Grid visualization:
///   0 1 2       8 7 6
///   3 4 5  -->  5 4 3
///   6 7 8       2 1 0
void cube::Cube::rotateFace180(int face)
{
    const int start{face * 9};
    int tempArray[9];

    for (int i{}; i < ROW * COLUMN; ++i)
    {
        tempArray[i] = cubeState[start + i];
    }

    cubeState[start + 0] = tempArray[8];
    cubeState[start + 1] = tempArray[7];
    cubeState[start + 2] = tempArray[6];
    cubeState[start + 3] = tempArray[5];
    cubeState[start + 4] = tempArray[4];
    cubeState[start + 5] = tempArray[3];
    cubeState[start + 6] = tempArray[2];
    cubeState[start + 7] = tempArray[1];
    cubeState[start + 8] = tempArray[0];
}

// Edge Cycling

/// Apply side effects for U (Up) face rotation
/// Cycles top rows: F→R→B→L→F (or reverse if CCW/180)
bool cube::Cube::rotateAdjacentU(Turn turn)
{
    std::array<int, 3> tmp;

    if (turn == Turn::CW)
    {
        // Save F top row
        for (int i = 0; i < 3; ++i)
            tmp[i] = cubeState[idx(Face::F, 0, i)];

        // F ← R
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::F, 0, i)] = cubeState[idx(Face::R, 0, i)];

        // R ← B
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::R, 0, i)] = cubeState[idx(Face::B, 0, i)];

        // B ← L
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::B, 0, i)] = cubeState[idx(Face::L, 0, i)];

        // L ← tmp (F)
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::L, 0, i)] = tmp[i];
    }
    else if (turn == Turn::CCW)
    {
        // Reverse cycle: F→L→B→R→F
        for (int i = 0; i < 3; ++i)
            tmp[i] = cubeState[idx(Face::F, 0, i)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::F, 0, i)] = cubeState[idx(Face::L, 0, i)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::L, 0, i)] = cubeState[idx(Face::B, 0, i)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::B, 0, i)] = cubeState[idx(Face::R, 0, i)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::R, 0, i)] = tmp[i];
    }
    else
    { // DOUBLE
        // Apply CW twice (or CCW twice, same result)
        rotateAdjacentU(Turn::CW);
        rotateAdjacentU(Turn::CW);
    }

    return true;
}

/// Apply side effects for D (Down) face rotation
/// Cycles bottom rows: F←R←B←L←F (opposite direction of U!)
bool cube::Cube::rotateAdjacentD(Turn turn)
{
    std::array<int, 3> tmp;

    if (turn == Turn::CW)
    {
        // Save F bottom row
        for (int i = 0; i < 3; ++i)
            tmp[i] = cubeState[idx(Face::F, 2, i)];

        // F ← L (reversed from U!)
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::F, 2, i)] = cubeState[idx(Face::L, 2, i)];

        // L ← B
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::L, 2, i)] = cubeState[idx(Face::B, 2, i)];

        // B ← R
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::B, 2, i)] = cubeState[idx(Face::R, 2, i)];

        // R ← tmp (F)
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::R, 2, i)] = tmp[i];
    }
    else if (turn == Turn::CCW)
    {
        for (int i = 0; i < 3; ++i)
            tmp[i] = cubeState[idx(Face::F, 2, i)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::F, 2, i)] = cubeState[idx(Face::R, 2, i)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::R, 2, i)] = cubeState[idx(Face::B, 2, i)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::B, 2, i)] = cubeState[idx(Face::L, 2, i)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::L, 2, i)] = tmp[i];
    }
    else
    { // DOUBLE
        rotateAdjacentD(Turn::CW);
        rotateAdjacentD(Turn::CW);
    }

    return true;
}

/// Apply side effects for R (Right) face rotation
/// Cycles right columns: U→F→D→B→U (with reversals for B)
bool cube::Cube::rotateAdjacentR(Turn turn)
{
    std::array<int, 3> tmp;

    if (turn == Turn::CW)
    {
        // Save U right column
        for (int i = 0; i < 3; ++i)
            tmp[i] = cubeState[idx(Face::U, i, 2)];

        // U ← F
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::U, i, 2)] = cubeState[idx(Face::F, i, 2)];

        // F ← D
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::F, i, 2)] = cubeState[idx(Face::D, i, 2)];

        // D ← B (reversed)
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::D, i, 2)] = cubeState[idx(Face::B, 2 - i, 0)];

        // B ← U (reversed)
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::B, i, 0)] = tmp[2 - i];
    }
    else if (turn == Turn::CCW)
    {
        for (int i = 0; i < 3; ++i)
            tmp[i] = cubeState[idx(Face::U, i, 2)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::U, i, 2)] = cubeState[idx(Face::B, 2 - i, 0)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::B, i, 0)] = cubeState[idx(Face::D, i, 2)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::D, i, 2)] = cubeState[idx(Face::F, i, 2)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::F, i, 2)] = tmp[i];
    }
    else
    { // DOUBLE
        rotateAdjacentR(Turn::CW);
        rotateAdjacentR(Turn::CW);
    }

    return true;
}

/// Apply side effects for L (Left) face rotation
/// Cycles left columns: U←F←D←B←U (opposite of R, with reversals)
bool cube::Cube::rotateAdjacentL(Turn turn)
{
    std::array<int, 3> tmp;

    if (turn == Turn::CW)
    {
        // Save U left column
        for (int i = 0; i < 3; ++i)
            tmp[i] = cubeState[idx(Face::U, i, 0)];

        // U ← B (reversed)
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::U, i, 0)] = cubeState[idx(Face::B, 2 - i, 2)];

        // B ← D (reversed)
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::B, i, 2)] = cubeState[idx(Face::D, 2 - i, 0)];

        // D ← F
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::D, i, 0)] = cubeState[idx(Face::F, i, 0)];

        // F ← U
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::F, i, 0)] = tmp[i];
    }
    else if (turn == Turn::CCW)
    {
        for (int i = 0; i < 3; ++i)
            tmp[i] = cubeState[idx(Face::U, i, 0)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::U, i, 0)] = cubeState[idx(Face::F, i, 0)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::F, i, 0)] = cubeState[idx(Face::D, i, 0)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::D, i, 0)] = cubeState[idx(Face::B, 2 - i, 2)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::B, i, 2)] = tmp[2 - i];
    }
    else
    { // DOUBLE
        rotateAdjacentL(Turn::CW);
        rotateAdjacentL(Turn::CW);
    }

    return true;
}

/// Apply side effects for F (Front) face rotation
/// Cycles: U↓→L→D↑→R→U (with reversals)
bool cube::Cube::rotateAdjacentF(Turn turn)
{
    std::array<int, 3> tmp;

    if (turn == Turn::CW)
    {
        // Save U bottom row
        for (int i = 0; i < 3; ++i)
            tmp[i] = cubeState[idx(Face::U, 2, i)];

        // U ← L (reversed)
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::U, 2, i)] = cubeState[idx(Face::L, 2 - i, 2)];

        // L ← D
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::L, i, 2)] = cubeState[idx(Face::D, 0, i)];

        // D ← R (reversed)
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::D, 0, i)] = cubeState[idx(Face::R, 2 - i, 0)];

        // R ← U
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::R, i, 0)] = tmp[i];
    }
    else if (turn == Turn::CCW)
    {
        for (int i = 0; i < 3; ++i)
            tmp[i] = cubeState[idx(Face::U, 2, i)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::U, 2, i)] = cubeState[idx(Face::R, i, 0)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::R, i, 0)] = cubeState[idx(Face::D, 0, i)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::D, 0, i)] = cubeState[idx(Face::L, i, 2)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::L, i, 2)] = tmp[2 - i];
    }
    else
    { // DOUBLE
        rotateAdjacentF(Turn::CW);
        rotateAdjacentF(Turn::CW);
    }

    return true;
}

/// Apply side effects for B (Back) face rotation
/// Cycles: U↑→R→D↓→L→U (opposite of F, with reversals)
bool cube::Cube::rotateAdjacentB(cube::Turn turn)
{
    std::array<int, 3> tmp;

    if (turn == Turn::CW)
    {
        // Save U top row
        for (int i = 0; i < 3; ++i)
            tmp[i] = cubeState[idx(Face::U, 0, i)];

        // U ← R (reversed)
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::U, 0, i)] = cubeState[idx(Face::R, 2 - i, 2)];

        // R ← D
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::R, i, 2)] = cubeState[idx(Face::D, 2, i)];

        // D ← L (reversed)
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::D, 2, i)] = cubeState[idx(Face::L, 2 - i, 0)];

        // L ← U
        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::L, i, 0)] = tmp[i];
    }
    else if (turn == Turn::CCW)
    {
        for (int i = 0; i < 3; ++i)
            tmp[i] = cubeState[idx(Face::U, 0, i)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::U, 0, i)] = cubeState[idx(Face::L, 2 - i, 0)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::L, i, 0)] = cubeState[idx(Face::D, 2, i)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::D, 2, i)] = cubeState[idx(Face::R, i, 2)];

        for (int i = 0; i < 3; ++i)
            cubeState[idx(Face::R, i, 2)] = tmp[2 - i];
    }
    else
    { // DOUBLE
        rotateAdjacentB(Turn::CW);
        rotateAdjacentB(Turn::CW);
    }

    return true;
}

void cube::Cube::rotateAdjacentFace(Face face, Turn turn)
{
    switch (face) {
        case Face::U: rotateAdjacentU(turn); break;
        case Face::R: rotateAdjacentR(turn); break;
        case Face::F: rotateAdjacentF(turn); break;
        case Face::D: rotateAdjacentD(turn); break;
        case Face::L: rotateAdjacentL(turn); break;
        case Face::B: rotateAdjacentB(turn); break;
    }
}

bool cube::Cube::applyRotation(int faceIndex, int turnIndex)
{
    if (faceIndex < 0 || faceIndex >= FACE)
    {
        return false;
    }
    if (turnIndex < 0 || turnIndex > 2)
    {
        return false;
    }

    if (turnIndex == 0) rotateFaceCW(faceIndex);
    else if (turnIndex == 1) rotateFaceCCW(faceIndex);
    else rotateFace180(faceIndex);

    rotateAdjacentFace(static_cast<Face>(faceIndex), static_cast<Turn>(turnIndex));

    return true;
}

bool cube::Cube::applyMove(int faceIndex, int turnIndex)
{
    return applyRotation(faceIndex, turnIndex);
}

void cube::Cube::randomize()
{
    // Initialize random number generator
    std::random_device rd;
    std::mt19937 gen(rd());

    // Determine random scramble length
    std::uniform_int_distribution<int> length_dist(24, 44);
    int scramble_length = length_dist(gen);

    // Determine which move to apply (0-5 for face, 0-2 for turn type)
    std::uniform_int_distribution<int> face_dist(0, 5);
    std::uniform_int_distribution<int> turn_dist(0, 2);

    // Apply random moves
    for (int i = 0; i < scramble_length; ++i)
    {
        int face = face_dist(gen);
        int turn = turn_dist(gen);
        applyMove(face, turn);
    }

    std::cout << "-> Cube randomized with " << scramble_length << " moves\n";
}