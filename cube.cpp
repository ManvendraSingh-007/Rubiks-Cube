#include <iostream>
#include <limits>
#include <bitset>
#include "cube.hpp"

cube::Cube::Cube()
{
    reset();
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

void cube::Cube::displayCube() const
{
    std::cout << "#========================================================#\n";
    std::cout << "    Face1    Face2    Face3    Face4    Face5    Face6\n";

    for (int row{}; row < ROW; ++row)
    {
        int index{row * 3};
        std::cout << "    ";
        for (int face{}; face < FACE; ++face)
        {
            for (int col{}; col < COLUMN; ++col)
            {
                std::cout << (cubeState[index]) << ' ';
                index++;
            }
            std::cout << "   ";
            index += 6;
        }
        std::cout << '\n';
    }

    std::cout << "#========================================================#\n";
}

void cube::Cube::displayFace(int face) const
{
    if (face > 5 || face < 0)
    {
        return;
    }

    int startFrom{face * 9};
    std::cout << "#========================================================#\n";
    std::cout << "  Face - " << (face) << "\n";

    for (int row = 0; row < ROW; row++)
    {
        std::cout << "    ";
        for (int col = 0; col < COLUMN; col++)
        {
            std::cout << cubeState[startFrom] << ' ';
            startFrom++;
        }
        std::cout << '\n';
    }
    std::cout << "#========================================================#\n";
}

void cube::Cube::displayCube3d() const
{
    std::cout << "#========================================================#\n";
    size_t index{1};
    std::cout << "[\n";
    for (size_t face = 0; face < FACE; ++face)
    {
        std::cout << "  Face " << face << ": [\n";
        for (size_t row = 0; row < ROW; ++row)
        {
            std::cout << "    [";
            for (size_t col = 0; col < COLUMN; ++col)
            {
                std::cout << cubeState[index - 1];
                if (!(col == COLUMN - 1))
                    std::cout << ", ";
                index++;
            }
            std::cout << "]";
            if (!(row == ROW - 1))
                std::cout << ", ";
            std::cout << "\n";
        }
        std::cout << "  ]";
        if (!(face == FACE - 1))
            std::cout << ", ";
        std::cout << "\n";
    }
    std::cout << "]\n";
    std::cout << "#========================================================#\n";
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

void cube::Cube::cubeOrientationGuide() const
{
    std::cout << R"(#================ Cube Orientation Guide ================#
Always START with White (U) on top and Green (F) facing you.
Then, for each face, REORIENT your cube as described below:

Input order of faces:
  0. U (White / top)     ->  Blue on top, White facing you
  1. R (Red / right)     ->  White on top, Red facing you
  2. F (Green / front)   ->  White on top, Green facing you
  3. D (Yellow / bottom) ->  Green on top, White at back
  4. L (Orange / left)   ->  White on top, Orange facing you
  5. B (Blue / back)     ->  White on top, Blue facing away
Enter stickers row by row (top to bottom, left to right).
#========================================================#


)";
}

void cube::Cube::inputCubeState()
{
    constexpr int MAX_COLOR = 6;

    std::array<int, MAX_COLOR + 1> global_counts{}; // total 0–9 per color
    std::bitset<MAX_COLOR> used_centers;            // track unique centers

    cubeOrientationGuide();

    for (int f = 0; f < FACE; ++f)
    {
        std::cout << "FACE " << f << " ("
                  << faceName(static_cast<cube::Face>(f)) << "):\n";

        for (int r = 0; r < ROW; ++r)
        {
            int val1{}, val2{}, val3{};
            bool row_invalid = false;

            std::cout << "  Row " << r + 1 << " -> ";
            if (!(std::cin >> val1 >> val2 >> val3))
            {
                std::cout << "Error: Invalid input. Please enter 3 integers between 0 and 5.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                --r;
                continue;
            }

            if (std::cin.peek() != '\n' && std::cin.peek() != EOF)
            {
                std::cout << "Error: Extra input detected. Enter exactly 3 numbers.\n";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                --r;
                continue;
            }

            // Range validation
            if ((val1 | val2 | val3) < 0 || val1 > 5 || val2 > 5 || val3 > 5)
            {
                std::cout << "Error: Values must be between 0 and 5.\n";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                --r;
                continue;
            }

            std::array<int, 3> vals{val1, val2, val3};
            std::array<int, MAX_COLOR + 1> rollback_count{};

            // Validate global count & center uniqueness
            for (int c = 0; c < COLUMN; ++c)
            {
                int input_val = vals[c];

                // Check if any color exceeds 9 total stickers
                if (global_counts[input_val] + rollback_count[input_val] >= 9)
                {
                    std::cout << "!!! Constraint Violated: Color "
                              << colorName(static_cast<Color>(input_val))
                              << " already used 9 times globally.\n";
                    row_invalid = true;
                    break;
                }

                // Check unique center
                if (r == 1 && c == 1 && used_centers.test(input_val))
                {
                    std::cout << "!!! Constraint Violated: Color "
                              << colorName(static_cast<Color>(input_val))
                              << " already used as a center.\n";
                    row_invalid = true;
                    break;
                }

                rollback_count[input_val]++;
            }

            if (row_invalid)
            {
                --r;
                continue;
            }

            // Commit center color
            if (r == 1)
                used_centers.set(val2);

            // Write into cube state
            int base = f * 9 + r * 3;
            cubeState[base + 0] = val1;
            cubeState[base + 1] = val2;
            cubeState[base + 2] = val3;

            // Update global counts
            for (int c = 0; c < COLUMN; ++c)
                global_counts[vals[c]]++;
        }
    }
}

std::string cube::Cube::serializeCube() const
{
    std::string out;
    out.reserve(STICKERS); // reserve 54 chars
    for (int i = 0; i < STICKERS; ++i)
        out += std::to_string(cubeState[i]);
    return out;
}

void cube::Cube::printSerializedCube() const
{
    for (auto &&i : cubeState)
    {
        std::cout << i;
    }
}

bool cube::Cube::applyMove(int faceIndex, int turnIndex)
{
    if (faceIndex < 0 || faceIndex >= FACE)
        return false;
    if (turnIndex < 0 || turnIndex > 2)
        return false;

    cube::Face f = static_cast<cube::Face>(faceIndex); // if faceIndex = 0, -> Face::U
    cube::Turn t = static_cast<cube::Turn>(turnIndex); // if turnIndex = 0, -> Turn::CW

    processMove(f, t); // (Face::U, Turn::CW)
    return true;
}

void cube::Cube::processMove(cube::Face face, cube::Turn turn)
{
    switch (face)
    {
    case Face::U:
        if (turn == Turn::CW) rotateU();
        else if (turn == Turn::CCW) rotateUprime();
        else rotateU2();
        break;
    case Face::R:
        if (turn == Turn::CW) rotateR();
        else if (turn == Turn::CCW) rotateRprime();
        else rotateR2();
        break;
    case Face::F:
        if (turn == Turn::CW) rotateF();
        else if (turn == Turn::CCW) rotateFprime();
        else rotateF2();
        break;
    case Face::D:
        if (turn == Turn::CW) rotateD();
        else if (turn == Turn::CCW) rotateDprime();
        else rotateD2();
        break;
    case Face::L:
        if (turn == Turn::CW) rotateL();
        else if (turn == Turn::CCW) rotateLprime();
        else rotateL2();
        break;
    case Face::B:
        if (turn == Turn::CW) rotateB();
        else if (turn == Turn::CCW) rotateBprime();
        else rotateB2();
        break;
    
    default:
        break;
    }
}

void cube::Cube::rotateFaceCW(int face)
{
    int start{face * 9};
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

void cube::Cube::rotateFaceCCW(int face)
{
    rotateFaceCW(face);
    rotateFaceCW(face);
    rotateFaceCW(face);
}

void cube::Cube::rotateFace180(int face)
{
    rotateFaceCW(face);
    rotateFaceCW(face);
}

// === U move (Up face clockwise) ===
// Affects top rows of F, R, B, L (row 0)
void cube::Cube::rotateU()
{
    rotateFaceCW(static_cast<int>(Face::U));

    std::array<int, 3> tmp;
    // Save front top row
    for (int i = 0; i < 3; ++i)
        tmp[i] = cubeState[idx(Face::F, 0, i)];

    // F.top <- R.top
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::F, 0, i)] = cubeState[idx(Face::R, 0, i)];

    // R.top <- B.top
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::R, 0, i)] = cubeState[idx(Face::B, 0, i)];

    // B.top <- L.top
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::B, 0, i)] = cubeState[idx(Face::L, 0, i)];

    // L.top <- tmp (old F.top)
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::L, 0, i)] = tmp[i];
}


void cube::Cube::rotateUprime()
{
    rotateU();
    rotateU();
    rotateU();
}
void cube::Cube::rotateU2()
{
    rotateU();
    rotateU();
}

// === D move (Down face clockwise) ===
// Affects bottom rows of F, R, B, L (row 2)
// Cycle direction mirrors U but on bottom row.
void cube::Cube::rotateD()
{
    rotateFaceCW(static_cast<int>(Face::D));

    std::array<int, 3> tmp;
    // Save front bottom row
    for (int i = 0; i < 3; ++i)
        tmp[i] = cubeState[idx(Face::F, 2, i)];

    // F.bottom <- L.bottom (instead of R)
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::F, 2, i)] = cubeState[idx(Face::L, 2, i)];

    // L.bottom <- B.bottom
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::L, 2, i)] = cubeState[idx(Face::B, 2, i)];

    // B.bottom <- R.bottom
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::B, 2, i)] = cubeState[idx(Face::R, 2, i)];

    // R.bottom <- tmp (old F.bottom)
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::R, 2, i)] = tmp[i];
}


void cube::Cube::rotateDprime()
{
    rotateD();
    rotateD();
    rotateD();
}
void cube::Cube::rotateD2()
{
    rotateD();
    rotateD();
}

// === R move (Right face clockwise) ===
// Affects right column of U, right column of F, right column of D, left column of B (note: B uses column 0 and reversed)
void cube::Cube::rotateR()
{
    rotateFaceCW(static_cast<int>(Face::R));

    std::array<int, 3> tmp;
    // save U right column (row 0..2, col 2)
    for (int i = 0; i < 3; ++i)
        tmp[i] = cubeState[idx(Face::U, i, 2)];

    // U.col2 <- F.col2
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::U, i, 2)] = cubeState[idx(Face::F, i, 2)];

    // F.col2 <- D.col2
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::F, i, 2)] = cubeState[idx(Face::D, i, 2)];

    // D.col2 <- reversed(B.col0)
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::D, i, 2)] = cubeState[idx(Face::B, 2 - i, 0)];

    // B.col0 <- reversed(tmp)  (tmp was U.col2
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::B, i, 0)] = tmp[2 - i];
}

void cube::Cube::rotateRprime()
{
    rotateR();
    rotateR();
    rotateR();
}
void cube::Cube::rotateR2()
{
    rotateR();
    rotateR();
}

// === L move (Left face clockwise) ===
// Affects left column of U, left column of F, left column of D, right column of B (note reversal for B)
void cube::Cube::rotateL()
{
    rotateFaceCW(static_cast<int>(Face::L));

    std::array<int, 3> tmp;
    // save U.col0 (top->bottom)
    for (int i = 0; i < 3; ++i)
        tmp[i] = cubeState[idx(Face::U, i, 0)];

    // U.col0 <- reversed(B.col2)
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::U, i, 0)] = cubeState[idx(Face::B, 2 - i, 2)];

    // B.col2 <- reversed(D.col0)
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::B, i, 2)] = cubeState[idx(Face::D, 2 - i, 0)];

    // D.col0 <- F.col0
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::D, i, 0)] = cubeState[idx(Face::F, i, 0)];

    // F.col0 <- tmp (old U.col0)
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::F, i, 0)] = tmp[i];
}

void cube::Cube::rotateLprime()
{
    rotateL();
    rotateL();
    rotateL();
}
void cube::Cube::rotateL2()
{
    rotateL();
    rotateL();
}

// === F move (Front face clockwise) ===
// Affects bottom row of U, right column of L, top row of D, left column of R (with some reversals)
void cube::Cube::rotateF()
{
    rotateFaceCW(static_cast<int>(Face::F));

    std::array<int, 3> tmp;
    // save U bottom row (row 2)
    for (int i = 0; i < 3; ++i)
        tmp[i] = cubeState[idx(Face::U, 2, i)];

    // U.bottom <- L.col2 (read top->bottom reversed)
    // U[2][0] = L[2][2], U[2][1] = L[1][2], U[2][2] = L[0][2]
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::U, 2, i)] = cubeState[idx(Face::L, 2 - i, 2)];

    // L.col2 <- D.top (row 0 left->right)
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::L, i, 2)] = cubeState[idx(Face::D, 0, i)];

    // D.top <- R.col0 (read top->bottom reversed)
    // D[0][0] = R[2][0], D[0][1] = R[1][0], D[0][2] = R[0][0]
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::D, 0, i)] = cubeState[idx(Face::R, 2 - i, 0)];

    // R.col0 <- tmp (old U.bottom) top->bottom
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::R, i, 0)] = tmp[i];
}

void cube::Cube::rotateFprime()
{
    rotateF();
    rotateF();
    rotateF();
}
void cube::Cube::rotateF2()
{
    rotateF();
    rotateF();
}

// === B move (Back face clockwise) ===
// Affects top row of U, left column of L, bottom row of D, right column of R (with reversals)
void cube::Cube::rotateB()
{
    rotateFaceCW(static_cast<int>(Face::B));

    std::array<int, 3> tmp;
    // save U top row
    for (int i = 0; i < 3; ++i)
        tmp[i] = cubeState[idx(Face::U, 0, i)];

    // U.top <- R.col2 (read top->bottom reversed)
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::U, 0, i)] = cubeState[idx(Face::R, 2 - i, 2)];

    // R.col2 <- D.bottom (row 2 left->right)
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::R, i, 2)] = cubeState[idx(Face::D, 2, i)];

    // D.bottom <- L.col0 (read top->bottom reversed)
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::D, 2, i)] = cubeState[idx(Face::L, 2 - i, 0)];

    // L.col0 <- tmp (old U.top) top->bottom
    for (int i = 0; i < 3; ++i)
        cubeState[idx(Face::L, i, 0)] = tmp[i];
}

void cube::Cube::rotateBprime()
{
    rotateB();
    rotateB();
    rotateB();
}
void cube::Cube::rotateB2()
{
    rotateB();
    rotateB();
}

int main()
{


    cube::Cube c;

    c.displayCube();
    int faces[] = {0,1,2,3,4,5};
    int turn = 0;

    for (int i{}; i < 6; i++)
    {
        for(int j{}; j < 4; j++)
        {
            c.applyMove(faces[i], turn);
            c.displayCube();
            std::cout << "\n\n";
        }
    }

    return 0;
}