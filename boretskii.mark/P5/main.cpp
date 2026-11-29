#include <iostream>
#include <stdexcept>
#include "shape.hpp"
#include "rectangle.hpp"
#include "bubble.hpp"
#include "polygon.hpp"

namespace boretskii {
  void printFrame(std::ostream &out, const rectangle_t &frame) {
    out << "Frame: pos=(" << frame.pos.x << ", " << frame.pos.y
        << "), width=" << frame.width << ", height=" << frame.height << "\n";
  }

  void printShape(const Shape &shape) {
    std::cout << "Area: " << shape.getArea() << "\n";
    printFrame(std::cout, shape.getFrameRect());
  }

  void printTotalInfo(const Shape *const *shapes, size_t count) {
    double total_area = 0.0;
    double min_x = shapes[0]->getFrameRect().pos.x - shapes[0]->getFrameRect().width / 2.0;
    double max_x = shapes[0]->getFrameRect().pos.x + shapes[0]->getFrameRect().width / 2.0;
    double min_y = shapes[0]->getFrameRect().pos.y - shapes[0]->getFrameRect().height / 2.0;
    double max_y = shapes[0]->getFrameRect().pos.y + shapes[0]->getFrameRect().height / 2.0;

    for (size_t i = 0; i < count; ++i) {
      total_area += shapes[i]->getArea();
      rectangle_t frame = shapes[i]->getFrameRect();
      double left = frame.pos.x - frame.width / 2.0;
      double right = frame.pos.x + frame.width / 2.0;
      double bottom = frame.pos.y - frame.height / 2.0;
      double top = frame.pos.y + frame.height / 2.0;

      if (left < min_x) { min_x = left; }
      if (right > max_x) { max_x = right; }
      if (bottom < min_y) { min_y = bottom; }
      if (top > max_y) { max_y = top; }
    }

    std::cout << "Total area: " << total_area << "\n";
    rectangle_t total_frame = {
      max_x - min_x, 
      max_y - min_y, 
      {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0}
    };
    std::cout << "Total ";
    printFrame(std::cout, total_frame);
  }
}

int main() {
  using namespace boretskii;

  Rectangle rect(4.0, 5.0, {0.0, 0.0});
  Bubble bubble(3.0, {10.0, 10.0}, {11.0, 11.0});
  point_t vertices[] = {{-2.0, -2.0}, {2.0, -2.0}, {0.0, 3.0}};
  Polygon poly(vertices, 3);

  Shape *shapes[] = {&rect, &bubble, &poly};
  const size_t count = 3;

  std::cout << "--- Before scaling ---\n";
  for (size_t i = 0; i < count; ++i) {
    printShape(*shapes[i]);
  }
  printTotalInfo(shapes, count);

  point_t pivot;
  double factor;
  std::cout << "\nEnter scale point (x y) and factor: ";
  if (!(std::cin >> pivot.x >> pivot.y >> factor) || factor <= 0.0) {
    std::cerr << "Invalid input\n";
    return 1;
  }

  for (size_t i = 0; i < count; ++i) {
    point_t center = shapes[i]->getFrameRect().pos;
    double dx = (center.x - pivot.x) * (factor - 1.0);
    double dy = (center.y - pivot.y) * (factor - 1.0);
    shapes[i]->move(dx, dy);
    shapes[i]->scale(factor);
  }

  std::cout << "\n--- After scaling ---\n";
  for (size_t i = 0; i < count; ++i) {
    printShape(*shapes[i]);
  }
  printTotalInfo(shapes, count);

  return 0;
}
