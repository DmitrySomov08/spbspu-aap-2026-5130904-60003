#include "ellipse.hpp"

#include <stdexcept>

namespace khaustov {
  const double PI = 3.1415926535;

  Ellipse::Ellipse(const point_t& center, double radiusX, double radiusY)
  {
    if (radiusX <= 0 || radiusY <= 0) {
      throw std::invalid_argument("Incorrect data");
    }
    center_ = center;
    radiusX_ = radiusX;
    radiusY_ = radiusY;
  }

  double Ellipse::getArea() const
  {
    return PI * radiusX_ * radiusY_;;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    double width = 2 * radiusX_;
    double height = 2 * radiusY_;

    const rectangle_t frameRect = { width , height , center_ };

    return frameRect;
  }

  void Ellipse::move(const point_t& point)
  {
    center_ = point;
  }

  void Ellipse::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ellipse::scale(double factor)
  {
    if (factor <= 0) {
      throw std::invalid_argument("Incorrect factor");
    }
    radiusX_ *= factor;
    radiusY_ *= factor;
  }
}
