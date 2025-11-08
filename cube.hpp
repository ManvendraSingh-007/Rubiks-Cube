#pragma once
#include <array>

namespace cube
{

    class Cube
    {
    private:
        std::array<int, 54> cubeState;

    public:
        Cube();
        void reset();
        void displayCube() const;
        void displayFace(int face) const;
        void displayCube3d() const;
        bool isSolved() const;


        static constexpr int FACE{6};
        static constexpr int ROW{3};
        static constexpr int COLUMN{3};
    };

}