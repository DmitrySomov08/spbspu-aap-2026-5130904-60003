#include "ellipse.hpp"
#include <stdexcept>

namespace {
constexpr double pi = 3.1415926535;
constexpr double diameter_factor = 2.0;
} // namespace

polohov::Ellipse::Ellipse(const point_t &pos, double rad_x, double rad_y)
    : pos(pos), rad_x(rad_x), rad_y(rad_y) {
  if (rad_x <= 0.0 || rad_y <= 0.0) {
    throw std::invalid_argument("Wrong radiuses");
  }
}

double polohov::Ellipse::getArea() const { return pi * rad_x * rad_y; }

polohov::rectangle_t polohov::Ellipse::getFrameRect() const {
  return {diameter_factor * rad_x, diameter_factor * rad_y, pos};
}

void polohov::Ellipse::move(const point_t &pos) { this->pos = pos; }

void polohov::Ellipse::move(double dx, double dy) {
  move({pos.x + dx, pos.y + dy});
}

void polohov::Ellipse::scale(double factor) {
  if (factor <= 0.0) {
    throw std::invalid_argument("Wrong scale factor");
  }

  rad_x *= factor;
  rad_y *= factor;
}
