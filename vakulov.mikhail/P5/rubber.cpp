#include "rubber.hpp"

#include <cmath>
#include <stdexcept>

vakulov::Rubber::Rubber(const point_t& outerCenter, const double outerRadius,
    const point_t& innerCenter, const double innerRadius):
  innerCenter_(innerCenter),
  outerOffset_{outerCenter.x - innerCenter.x, outerCenter.y - innerCenter.y},
  outerRadius_(outerRadius),
  innerRadius_(innerRadius)
{
  if ((innerRadius <= 0.0) || (outerRadius <= innerRadius)) {
    throw std::invalid_argument("inv rubber radii");
  }
  const double dx = outerOffset_.x;
  const double dy = outerOffset_.y;
  const double distance = std::sqrt(dx * dx + dy * dy);
  if ((distance == 0.0) || (distance >= outerRadius - innerRadius)) {
    throw std::invalid_argument("inv rubber centers");
  }
}

double vakulov::Rubber::getArea() const
{
  const double pi = 3.1415;
  return pi * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
}

vakulov::rectangle_t vakulov::Rubber::getFrameRect() const
{
  const double diamMult = 2.0;
  const double diameter = outerRadius_ * diamMult;
  const point_t outerCenter{innerCenter_.x + outerOffset_.x, innerCenter_.y + outerOffset_.y};
  return {diameter, diameter, outerCenter};
}

void vakulov::Rubber::move(const point_t& pos)
{
  innerCenter_ = pos;
}

void vakulov::Rubber::move(const double dx, const double dy)
{
  move({innerCenter_.x + dx, innerCenter_.y + dy});
}

void vakulov::Rubber::scale(const double mult)
{
  if (mult <= 0.0) {
    throw std::invalid_argument("inv scale");
  }
  outerOffset_.x *= mult;
  outerOffset_.y *= mult;
  outerRadius_ *= mult;
  innerRadius_ *= mult;
}
