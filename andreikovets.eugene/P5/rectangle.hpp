#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace andreikovets {
  class Rectangle: public Shape {
  public:
    Rectangle(double width, double height, const point_t& pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& newPos) override;
    void move(double addX, double addY) override;

  protected:
    void scaleShape(double factor) override;

  private:
    double width_;
    double height_;
    point_t pos_;
  };
}

#endif
