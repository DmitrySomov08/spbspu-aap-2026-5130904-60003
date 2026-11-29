//
// Created by Светослав Полохов on 29.11.2026.
//
#include "ellipse.hpp"
#include <stdexcept>

const double PI = 3.1415926535;

polohov::Ellipse::Ellipse(const point_t &posN, double new_radX,
                          double new_radY) {
  pos = posN;
  if ((new_radX <= 0.0) || (new_radY <= 0.0)) {
    throw std::invalid_argument("Wrong radiuses");
  }
  radX = new_radX;
  radY = new_radY;
}

double polohov::Ellipse::getArea() const { return PI * radX * radY; }
polohov::rectangle_t polohov::Ellipse::getFrameRect() const {
  return {2.0 * radX, 2.0 * radY, pos};
}
void polohov::Ellipse::move(const point_t &posN) { pos = posN; }
void polohov::Ellipse::move(double dx, double dy) {
  move({pos.x + dx, pos.y + dy});
}
void polohov::Ellipse::scale(double nfactor) {
  if (nfactor <= 0.0) {
    throw std::invalid_argument("Wrong scale factor");
  }
  radX *= nfactor;
  radY *= nfactor;
}
