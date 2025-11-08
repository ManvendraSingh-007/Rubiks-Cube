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
        void cubeOrientationGuide() const;
        void inputCubeState();
        std::string serializeCube() const;
        void printSerializedCube() const;
        bool isSolved() const;

    };

}