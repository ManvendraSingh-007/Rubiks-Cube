#pragma once
#include "cubeDefining.hpp"
#include <array>
#include <initializer_list>

namespace cube {

class Cube {
private:
  std::array<Color, STICKERS> cubeState;
  void rotateFaceCW(Face face);
  void rotateFaceCCW(Face face);
  void rotateFace180(Face face);

  bool applyRotation(Face faceIndex, Turn turnIndex);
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
  Cube(std::initializer_list<Color> cubeList);
  bool colorMode = false;

  void reset();

  void cubeOrientationGuide() const;
  std::string serializeCube() const;
  void printSerializedCube() const;
  void displayFace(Face face) const;
  void displayCrossMap() const;
  void displayCube3d() const;
  void displayCube() const;
  bool isSolved() const;
  void inputCubeState();
  void randomize();

  bool applyMove(Face face, Turn turn);
};

} // namespace cube
