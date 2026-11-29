#ifndef POLYGON_HPP
#define POLYGON_HPP
#include <cstddef>
#include "shape.hpp"

class Polygon : public Shape
{
private:
  size_t count_;
  point_t *ptr_;

public:
  Polygon(const point_t *ptr, size_t count);
  ~Polygon() override;

  point_t getCentroid() const;

  double getArea() const override;

  rectangle_t getFrameRect() const override;

  void move(const point_t &new_pos) override;

  void move(double delta_x, double delta_y) override;

  void scale(double factor) override;
};

#endif
