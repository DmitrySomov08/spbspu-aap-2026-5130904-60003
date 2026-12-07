#include "square.hpp"

#include <stdexcept>

kovalenko::Square::Square(const point_t& center, double side) :
  pos_(center),
  side_(side)
{
  if (side_ <= 0.0) {
    throw std::invalid_argument("Square side must be positive");
  }
}

double kovalenko::Square::getArea() const
{
  return side_ * side_;
}

kovalenko::rectangle_t kovalenko::Square::getFrameRect() const
{
  return { side_, side_, pos_ };
}

void kovalenko::Square::move(const point_t& new_pos)
{
  pos_ = new_pos;
}

void kovalenko::Square::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void kovalenko::Square::scale(double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  side_ *= factor;
}
