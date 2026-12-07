#include "rectangle.hpp"

#include <stdexcept>

kovalenko::Rectangle::Rectangle(const point_t& center, double width, double height):
  pos_(center),
  width_(width),
  height_(height)
{
  if ((width_ <= 0.0) || (height_ <= 0.0)) {
    throw std::invalid_argument("Rectangle width and height must be positive");
  }
}

double kovalenko::Rectangle::getArea() const
{
  return width_ * height_;
}

kovalenko::rectangle_t kovalenko::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void kovalenko::Rectangle::move(const point_t& new_pos)
{
  pos_ = new_pos;
}

void kovalenko::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void kovalenko::Rectangle::scale(double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  width_ *= factor;
  height_ *= factor;
}
