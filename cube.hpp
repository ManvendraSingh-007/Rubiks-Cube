#pragma once
#include <array>

namespace cube
{

    class Cube
    {
    private:
        std::array<int, 54> cubeState;
        void rotateFaceCW(int face);
        void rotateFaceCCW(int face);
        void rotateFace180(int face);

    public:
        Cube();
        void reset();
        void displayCube() const;
        void displayFace(int face) const;
        void displayCube3d() const;
        void cubeOrientationGuide() const;
        void inputCubeState();
        std::string serializeCube() const;
        void printSerializedCube() const;
        bool isSolved() const;

        bool applyMove(int face, int turn) noexcept;
        void applyMove(Face face, Turn turn) noexcept;

    };

}