#ifndef VAKULOV_RECTANGLE_HPP
#define VAKULOV_RECTANGLE_HPP

#include "shape.hpp"

namespace vakulov {
  class Rectangle: public Shape {
  public:
    Rectangle(const point_t& center, double width, double height);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double mult) override;

  private:
    point_t center_;
    double width_;
    double height_;
  };
}

#endif
