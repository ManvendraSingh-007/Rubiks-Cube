#pragma once
#include <array>
#include "cubeDefining.hpp"

namespace cube
{

    class Cube
    {
    private:
        std::array<int, 54> cubeState;
        void rotateFaceCW(int face);
        void rotateFaceCCW(int face);
        void rotateFace180(int face);
        void rotateU();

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

        bool applyMove(int face, int turn);
        void processMove(cube::Face face, cube::Turn turn);

    };

}