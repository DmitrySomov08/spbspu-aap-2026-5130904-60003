#ifndef METHODS_HPP
#define METHODS_HPP

#include <cstddef>

#include "base-types.hpp"

namespace khaustov {
  class Shape;

  double abs(double number);
  double min(double number1, double number2);
  double max(double number1, double number2);
  char getSign(double number);
  void printFrameRect(const rectangle_t& frameRect);
  rectangle_t getCommonFrameRect(const rectangle_t* frameRects, size_t count);
  void scaleShapes(Shape** figures, size_t count, const point_t& scalePoint, double factor);
  void printInfo(const Shape* const* figures, size_t count);
  void deleteFigures(Shape** shapes, size_t count);
}

#endif
