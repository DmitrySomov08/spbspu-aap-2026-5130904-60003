//
// Created by Светослав Полохов on 29.11.2026.
//

#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP
#include "base-types.hpp"
#include "shape.hpp"

namespace polohov {
class Rectangle : public Shape {
public:
  Rectangle(const rectangle_t &rectangle);
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t &pos) override;
  void move(double dx, double dy) override;
  void scale(double factor) override;

private:
  rectangle_t rectangle_;
};
} // namespace polohov
#endif
