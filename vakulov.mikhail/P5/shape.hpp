#ifndef VAKULOV_SHAPE_HPP
#define VAKULOV_SHAPE_HPP

#include "base-types.hpp"

namespace vakulov {
  class Shape {
  public:
    virtual ~Shape();
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& pos) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void scale(double mult) = 0;
  };
}

#endif
