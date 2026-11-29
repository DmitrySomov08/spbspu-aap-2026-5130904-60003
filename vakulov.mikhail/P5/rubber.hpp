#ifndef VAKULOV_RUBBER_HPP
#define VAKULOV_RUBBER_HPP

#include "shape.hpp"

namespace vakulov {
  class Rubber: public Shape {
  public:
    Rubber(const point_t& outerCenter, double outerRadius, const point_t& innerCenter,
        double innerRadius);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double mult) override;

  private:
    point_t innerCenter_;
    point_t outerOffset_;
    double outerRadius_;
    double innerRadius_;
  };
}

#endif
