#ifndef VAKULOV_DIAMOND_HPP
#define VAKULOV_DIAMOND_HPP

#include "shape.hpp"

namespace vakulov {
  class Diamond: public Shape {
  public:
    Diamond(const point_t& center, double horizontalDiagonal, double verticalDiagonal);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double mult) override;

  private:
    point_t center_;
    double horizontalDiagonal_;
    double verticalDiagonal_;
  };
}

#endif
