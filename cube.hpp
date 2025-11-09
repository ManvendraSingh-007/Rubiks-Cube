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


        void rotateU();
        void rotateR();
        void rotateF();
        void rotateD();
        void rotateL();
        void rotateB();

        void rotateUprime();
        void rotateRprime();
        void rotateFprime();
        void rotateDprime();
        void rotateLprime();
        void rotateBprime();

        void rotateU2();
        void rotateR2();
        void rotateF2();
        void rotateD2();
        void rotateL2();
        void rotateB2();

    public:
        Cube();
        Cube(std::initializer_list<int> cubeList)
        {
            if (cubeList.size() != cubeState.size())
            {
                throw std::invalid_argument("initializer list must contain 54 elements");
            }
            std::copy(cubeList.begin(), cubeList.end(), cubeState.begin());
        }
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