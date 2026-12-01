#include "bubble.hpp"

#include <cmath>
#include <stdexcept>

namespace
{
  constexpr double diameter_multiplier = 2.0;
}

namespace boretskii
{
  Bubble::Bubble(double radius, const point_t& geo_center, const point_t& real_center):
    radius_(radius),
    geo_center_(geo_center),
    real_center_(real_center)
  {
    const double dx = real_center_.x - geo_center_.x;
    const double dy = real_center_.y - geo_center_.y;
    const double distance_sq = dx * dx + dy * dy;

    if (radius_ <= 0.0 || distance_sq == 0.0 || distance_sq >= radius_ * radius_)
    {
      throw std::invalid_argument("ERROR");
    }
  }

  double Bubble::getArea() const
  {
    return M_PI * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return {diameter_multiplier * radius_, diameter_multiplier * radius_, geo_center_};
  }

  void Bubble::move(const point_t& point)
  {
    const double dx = point.x - geo_center_.x;
    const double dy = point.y - geo_center_.y;

    move(dx, dy);
  }

  void Bubble::move(double dx, double dy)
  {
    real_center_.x += dx;
    real_center_.y += dy;
    geo_center_.x += dx;
    geo_center_.y += dy;
  }

  void Bubble::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("ERROR");
    }

    real_center_.x = geo_center_.x + k * (real_center_.x - geo_center_.x);
    real_center_.y = geo_center_.y + k * (real_center_.y - geo_center_.y);
    radius_ *= k;
  }
}
