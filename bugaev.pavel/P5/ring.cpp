#include "ring.hpp"

#include <stdexcept>

namespace bugaev {
const double pi = 3.1415;
const double two = 2.0;
} // namespace bugaev

bugaev::Ring::Ring(const point_t &center, double outer_radius,
                   double inner_radius)
    : center_(center), outer_radius_(outer_radius),
      inner_radius_(inner_radius) {
  if ((inner_radius_ <= 0.0) || (outer_radius_ <= inner_radius_))

  {
    throw std::invalid_argument("ring radius to meet the codition");
  }
}

double bugaev::Ring::getArea() const {
  return pi *
         ((outer_radius_ * outer_radius_) - (inner_radius_ * inner_radius_));
}

bugaev::rectangle_t bugaev::Ring::getFrameRect() const {
  const double diameter = outer_radius_ * two;
  return {diameter, diameter, center_};
}

void bugaev::Ring::move(const point_t &target) { center_ = target; }

void bugaev::Ring::move(double dx, double dy) {
  center_.x += dx;
  center_.y += dy;
}

void bugaev::Ring::scale(double factor) {
  if (factor <= 0.0)

  {
    throw std::invalid_argument("scale factor must be positive");
  }
  outer_radius_ *= factor;
  inner_radius_ *= factor;
}
