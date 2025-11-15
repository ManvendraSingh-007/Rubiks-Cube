#pragma once
#include <array>
#include <initializer_list>
#include <algorithm>
#include <stdexcept>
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

        bool applyRotation(int faceIndex, int turnIndex);
        void rotateAdjacentFace(Face face, Turn turn);
        bool rotateAdjacentU(Turn turn);
        bool rotateAdjacentD(Turn turn);
        bool rotateAdjacentR(Turn turn);
        bool rotateAdjacentL(Turn turn);
        bool rotateAdjacentF(Turn turn);
        bool rotateAdjacentB(Turn turn);

        void printSticker(int index) const;

    public:
        Cube();
        Cube(std::initializer_list<int> cubeList);
        bool colorMode {false};

        void reset();

        void cubeOrientationGuide() const;
        std::string serializeCube() const;
        void printSerializedCube() const;
        void displayFace(int face) const;
        void displayCrossMap() const;
        void displayCube3d() const;
        void displayCube() const;
        bool isSolved() const;
        void inputCubeState();
        void randomize();

        bool applyMove(int face, int turn);

    };

}