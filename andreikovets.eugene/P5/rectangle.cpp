#include "rectangle.hpp"

#include <stdexcept>

andreikovets::Rectangle::Rectangle(double width, double height, const point_t& pos):
  width_(width),
  height_(height),
  pos_(pos)
{
  if ((width_ <= 0.0) || (height_ <= 0.0)) {
    throw std::invalid_argument("Rectangle sizes must be positive");
  }
}

double andreikovets::Rectangle::getArea() const
{
  return width_ * height_;
}

andreikovets::rectangle_t andreikovets::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void andreikovets::Rectangle::move(const point_t& newPos)
{
  pos_ = newPos;
}

void andreikovets::Rectangle::move(double addX, double addY)
{
  pos_.x += addX;
  pos_.y += addY;
}

void andreikovets::Rectangle::scaleShape(double factor)
{
  width_ *= factor;
  height_ *= factor;
}
