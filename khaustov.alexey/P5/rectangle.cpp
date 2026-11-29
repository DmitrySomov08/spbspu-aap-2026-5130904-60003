#include "rectangle.hpp"

#include <stdexcept>

namespace khaustov {
  Rectangle::Rectangle(double width, double height, const point_t& center)
  {
    if (width <= 0 || height <= 0) {
      throw std::invalid_argument("Incorrect data");
    }
    width_ = width;
    height_ = height;
    center_ = center;
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    rectangle_t frameRect{};
    frameRect.width = width_;
    frameRect.height = height_;
    frameRect.center = center_;

    return frameRect;
  }

  void Rectangle::move(const point_t& point)
  {
    center_ = point;
  }

  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    if (factor <= 0) {
      throw std::invalid_argument("Incorrect factor");
    }
    width_ *= factor;
    height_ *= factor;
  }
}
