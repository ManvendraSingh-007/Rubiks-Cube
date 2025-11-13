#include <iostream>
#include <bitset>
#include <limits>
#include "cube.hpp"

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
                printSticker(index);
                std::cout << ' ';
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
            printSticker(startFrom);
            std::cout << ' ';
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
                printSticker(index - 1);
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

void cube::Cube::displayCrossMap() const
{
    std::cout << "#========================================================#\n";

    for (int i{45}; i < 54; ++i)
    {
        if (i % 3 == 0)
        {
            std::cout << '\n';
            std::cout << "      ";
        }

        printSticker(i);
        std::cout << ' ';
    }

    std::cout << '\n';
    for (int i{}; i < 3; ++i)
    {
        int startIndex[4] = {9 * 4 + 3 * i, 9 * 0 + 3 * i, 9 * 1 + 3 * i, 9 * 3 + 3 * i};
        int startFrom = startIndex[0];
        for (int j{}; j < 12; ++j)
        {
            if (j % 3 == 0)
                startFrom = startIndex[j / 3];
            printSticker(startFrom);
            std::cout << ' ';
            startFrom++;
        }
        if (i + 1 <= 2)
        {
            std::cout << '\n';
        }
    }

    for (int i{18}; i < 27; ++i)
    {
        if (i % 3 == 0)
        {
            std::cout << '\n';
            std::cout << "      ";
        }

        printSticker(i);
        std::cout << ' ';
    }

    std::cout << "\n\n#========================================================#\n";
}

void cube::Cube::printSticker(int index) const
{
    if (colorMode)
        std::cout << colorName(static_cast<cube::Color>(cubeState[index]));
    else
        std::cout << cubeState[index];
}

std::string cube::Cube::serializeCube() const
{
    std::string out;
    out.reserve(STICKERS); // reserve 54 chars
    for (int i = 0; i < STICKERS; ++i)
    {
        if (colorMode)
            out += colorName(static_cast<cube::Color>(cubeState[i]));
        else
            out += std::to_string(cubeState[i]);
    }
    return out;
}

void cube::Cube::printSerializedCube() const
{
    for (auto &&i : cubeState)
    {
        if (colorMode)
            std::cout << colorName(static_cast<cube::Color>(i));
        else
            std::cout << i;
    }
}