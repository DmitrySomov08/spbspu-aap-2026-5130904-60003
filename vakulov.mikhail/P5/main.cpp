#include <algorithm>
#include <cstddef>
#include <iostream>

#include "diamond.hpp"
#include "rectangle.hpp"
#include "rubber.hpp"

namespace vakulov {
  bool read(point_t& pivot, double& mult);
  void scale(Shape* const shapes[], std::size_t count, const point_t& pivot,
      double mult);
  void print(const Shape* const shapes[], std::size_t count);
}

bool vakulov::read(point_t& pivot, double& mult)
{
  return (std::cin >> pivot.x >> pivot.y >> mult) && (mult > 0.0);
}

void vakulov::scale(Shape* const shapes[], const std::size_t count, const point_t& pivot,
    const double mult)
{
  for (std::size_t i = 0; i < count; i++) {
    Shape& shape = *shapes[i];
    const point_t oldPos = shape.getFrameRect().pos;
    const double x = pivot.x + (oldPos.x - pivot.x) * mult;
    const double y = pivot.y + (oldPos.y - pivot.y) * mult;

    shape.scale(mult);
    const point_t newPos = shape.getFrameRect().pos;
    shape.move(x - newPos.x, y - newPos.y);
  }
}

void vakulov::print(const Shape* const shapes[], const std::size_t count)
{
  const double half = 0.5;
  const rectangle_t first = shapes[0]->getFrameRect();
  double left = first.pos.x - first.width * half;
  double right = first.pos.x + first.width * half;
  double bottom = first.pos.y - first.height * half;
  double top = first.pos.y + first.height * half;
  double total = 0.0;

  for (std::size_t i = 0; i < count; i++) {
    const double area = shapes[i]->getArea();
    const rectangle_t frame = shapes[i]->getFrameRect();
    total += area;
    left = std::min(left, frame.pos.x - frame.width * half);
    right = std::max(right, frame.pos.x + frame.width * half);
    bottom = std::min(bottom, frame.pos.y - frame.height * half);
    top = std::max(top, frame.pos.y + frame.height * half);

    std::cout << i + 1 << " area: " << area << ", frame: ("
        << frame.pos.x << ", " << frame.pos.y << ") ("
        << frame.width << ", " << frame.height << ")\n";
  }

  const double width = right - left;
  const double height = top - bottom;
  const double x = left + width * half;
  const double y = bottom + height * half;
  std::cout << "total area: " << total << '\n';
  std::cout << "all frame: (" << x << ", " << y << ") (" << width << ", " << height << ")\n";
}

int main()
{
  const int inputError = 1;
  vakulov::point_t pivot{};
  double mult = 0.0;

  if (!vakulov::read(pivot, mult)) {
    std::cerr << "inv input\n";
    return inputError;
  }

  const vakulov::point_t rectCenter{1.0, 1.0};
  const double rectWidth = 4.0;
  const double rectHeight = 2.0;
  vakulov::Rectangle rect(rectCenter, rectWidth, rectHeight);

  const vakulov::point_t diamondCenter{-3.0, 2.0};
  const double horizontalDiagonal = 6.0;
  const double verticalDiagonal = 4.0;
  vakulov::Diamond diamond(diamondCenter, horizontalDiagonal, verticalDiagonal);

  const vakulov::point_t outerCenter{4.0, -2.0};
  const vakulov::point_t innerCenter{5.0, -2.0};
  const double outerRadius = 3.0;
  const double innerRadius = 1.0;
  vakulov::Rubber rubber(outerCenter, outerRadius, innerCenter, innerRadius);

  const std::size_t count = 3;
  vakulov::Shape* const shapes[count]{&rect, &diamond, &rubber};

  std::cout << "before\n";
  vakulov::print(shapes, count);
  vakulov::scale(shapes, count, pivot, mult);
  std::cout << "after\n";
  vakulov::print(shapes, count);

  return 0;
}
