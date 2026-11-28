#include "diamond.hpp"
#include <iostream>

Diamond::Diamond(double d1, double d2, point_t center):
  d1_(d1), d2_(d2), center_(center)
{
  if (d1_ <= 0 || d2_ <= 0) {
    throw std::invalid_argument("Error: bad size");
  }
}

double Diamond::getArea() const
{
  return (d1_ * d2_) / 2.0;
}

rectangle_t Diamond::getFrameRect() const 
{
  return {d1_, d2_, center_};
}

void Diamond::move(const point_t &newPos)
{
  center_ = newPos;
}

void Diamond::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void Diamond::scale(double factor)
{
  if (factor <= 0) {
    throw std::invalid_argument("Error: factor must be positive");
  }
  d1_ *= factor;
  d2_ *= factor;
};
