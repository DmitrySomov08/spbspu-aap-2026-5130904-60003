#include "diamond.hpp"

#include <stdexcept>

vakulov::Diamond::Diamond(const point_t& center,
    const double horizontalDiagonal, const double verticalDiagonal):
  center_(center),
  horizontalDiagonal_(horizontalDiagonal),
  verticalDiagonal_(verticalDiagonal)
{
  if ((horizontalDiagonal <= 0.0) || (verticalDiagonal <= 0.0)) {
    throw std::invalid_argument("inv diamond diagonals");
  }
}

double vakulov::Diamond::getArea() const
{
  const double half = 0.5;
  return horizontalDiagonal_ * verticalDiagonal_ * half;
}

vakulov::rectangle_t vakulov::Diamond::getFrameRect() const
{
  return {horizontalDiagonal_, verticalDiagonal_, center_};
}

void vakulov::Diamond::move(const point_t& pos)
{
  center_ = pos;
}

void vakulov::Diamond::move(const double dx, const double dy)
{
  move({center_.x + dx, center_.y + dy});
}

void vakulov::Diamond::scale(const double mult)
{
  if (mult <= 0.0) {
    throw std::invalid_argument("inv scale");
  }
  horizontalDiagonal_ *= mult;
  verticalDiagonal_ *= mult;
}
