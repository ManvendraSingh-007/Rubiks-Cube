#include <iostream>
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

    size_t index{0};
    int row1{0}, row2{3}, row3{6};
    for (int row{}; row < ROW; ++row)
    {
        std::cout << "    ";
        for (int face{}; face < FACE; ++face)
        {
            index = (face == 0) ? 0 : index + 6;
            for (int col{}; col < COLUMN; ++col)
            {
                std::cout << (cubeState[index]) << ' ';
                index++;
            }
            std::cout << "   ";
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

int main()
{

    cube::Cube abc;
    abc.displayCube3d();

    return 0;
}