#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace lagunov
{
  class Shape
  {
  public:
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& new_pos) = 0;
    virtual void move(double dx, double dy) = 0;
    void scale(double ratio);
    virtual ~Shape() = default;

  protected:
    virtual void scaleUnsafely(double ratio) = 0;
  };
}

#endif
