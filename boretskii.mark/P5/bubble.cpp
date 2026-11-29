#include "bubble.hpp"
#include <stdexcept>
#include <cmath>

namespace boretskii {
  constexpr double pi = 3.141592653589793;

  Bubble::Bubble(double radius, point_t geo_center, point_t real_center)
      : radius_(radius), geo_center_(geo_center), real_center_(real_center) {
    if (radius_ <= 0.0) {
      throw std::invalid_argument("Invalid bubble radius");
    }
  }

  double Bubble::getArea() const {
    return pi * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const {
    return {2.0 * radius_, 2.0 * radius_, geo_center_};
  }

  void Bubble::move(const point_t &pos) {
    move(pos.x - geo_center_.x, pos.y - geo_center_.y);
  }

  void Bubble::move(double dx, double dy) {
    geo_center_.x += dx;
    geo_center_.y += dy;
    real_center_.x += dx;
    real_center_.y += dy;
  }

  void Bubble::scale(double factor) {
    if (factor <= 0.0) {
      throw std::invalid_argument("Invalid scale factor");
    }
    radius_ *= factor;
    real_center_.x = geo_center_.x + factor * (real_center_.x - geo_center_.x);
    real_center_.y = geo_center_.y + factor * (real_center_.y - geo_center_.y);
  }
}
