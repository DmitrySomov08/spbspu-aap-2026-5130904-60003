#include "ellipse.hpp"
#include "rectangle.hpp"
#include "square.hpp"
#include <iostream>

namespace polohov {
polohov::rectangle_t getBigFrame(polohov::Shape *const shapes[], size_t count) {
  polohov::rectangle_t first = shapes[0]->getFrameRect();

  double minX = first.pos.x - first.width / 2.0;
  double maxX = first.pos.x + first.width / 2.0;
  double minY = first.pos.y - first.height / 2.0;
  double maxY = first.pos.y + first.height / 2.0;

  for (std::size_t i = 1; i < count; ++i) {
    polohov::rectangle_t frame = shapes[i]->getFrameRect();

    double left = frame.pos.x - frame.width / 2.0;
    double right = frame.pos.x + frame.width / 2.0;
    double bottom = frame.pos.y - frame.height / 2.0;
    double top = frame.pos.y + frame.height / 2.0;

    if (left < minX) {
      minX = left;
    }
    if (right > maxX) {
      maxX = right;
    }
    if (bottom < minY) {
      minY = bottom;
    }
    if (top > maxY) {
      maxY = top;
    }
  }

  return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
}
void printFrameRect(const polohov::rectangle_t &frame) {
  std::cout << "  Width: " << frame.width << '\n';
  std::cout << "  Height: " << frame.height << '\n';
  std::cout << "  Center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
}
void printInfo(polohov::Shape *const shapes[], const char *const names[],
               size_t count) {

  double totalArea = 0.0;

  for (size_t i = 0; i < count; ++i) {
    std::cout << names[i] << ":\n";

    double area = shapes[i]->getArea();
    totalArea += area;

    std::cout << "  Area: " << area << '\n';

    std::cout << "  Frame rectangle:\n";
    printFrameRect(shapes[i]->getFrameRect());

    std::cout << '\n';
  }

  std::cout << "Total area: " << totalArea << '\n';

  std::cout << "Overall frame rectangle:\n";
  printFrameRect(getBigFrame(shapes, count));
}
void scaleShapes(polohov::Shape *const shapes[], std::size_t count,
                 const polohov::point_t &point, double factor) {

  for (std::size_t i = 0; i < count; ++i) {

    polohov::point_t oldPos = shapes[i]->getFrameRect().pos;

    polohov::point_t newPos = {point.x + (oldPos.x - point.x) * factor,
                               point.y + (oldPos.y - point.y) * factor};

    shapes[i]->move(newPos);

    shapes[i]->scale(factor);
  }
}

} // namespace polohov

int main() {
  polohov::Rectangle rectangle({4.0, 2.0, {1.0, 1.0}});

  polohov::Square square({-2.0, 1.0}, 3.0);

  polohov::Ellipse ellipse({3.0, -1.0}, 2.0, 1.0);

  polohov::Shape *shapes[] = {&rectangle, &square, &ellipse};

  const char *names[] = {"Rectangle", "Square", "Ellipse"};

  const size_t count = 3;

  std::cout << "=== BEFORE SCALING ===\n";
  printInfo(shapes, names, count);

  polohov::point_t point{};
  double factor = 0.0;

  std::cout << "Enter scaling point (x y) and factor: ";

  if (!(std::cin >> point.x >> point.y >> factor) || factor <= 0.0) {

    std::cerr << "Error: invalid scaling parameters\n";
    return 1;
  }
  scaleShapes(shapes, count, point, factor);
  std::cout << "=== AFTER SCALING ===\n";
  printInfo(shapes, names, count);

  return 0;
};
