#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace andreikovets {
  class Shape {
  public:
    virtual ~Shape() = default;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& newPos) = 0;
    virtual void move(double addX, double addY) = 0;
    void scale(double factor);

  protected:
    virtual void scaleShape(double factor) = 0;
  };
}

#endif
