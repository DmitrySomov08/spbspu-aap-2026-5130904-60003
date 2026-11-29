#include <iostream>
#include <stdexcept>
#include "base-types.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "bubble.hpp"
#include "polygon.hpp"

namespace boretskii {
  void printInfo(Shape** shapes, size_t count)
  {
    double total_area = 0.0;
    
    rectangle_t first_frame = shapes[0]->getFrameRect();
    double min_x = first_frame.pos.x - first_frame.width / 2.0;
    double max_x = first_frame.pos.x + first_frame.width / 2.0;
    double min_y = first_frame.pos.y - first_frame.height / 2.0;
    double max_y = first_frame.pos.y + first_frame.height / 2.0;

    for (size_t i = 0; i < count; ++i) {
      double area = shapes[i]->getArea();
      rectangle_t frame = shapes[i]->getFrameRect();
      
      total_area += area;

      std::cout << "Shape " << i + 1 << " Area: " << area << "\n";
      std::cout << "Frame: " << frame.width << "x" << frame.height 
                << " at (" << frame.pos.x << ", " << frame.pos.y << ")\n";

      double left = frame.pos.x - frame.width / 2.0;
      double right = frame.pos.x + frame.width / 2.0;
      double bottom = frame.pos.y - frame.height / 2.0;
      double top = frame.pos.y + frame.height / 2.0;

      if (left < min_x) {
        min_x = left;
      }
      if (right > max_x) {
        max_x = right;
      }
      if (bottom < min_y) {
        min_y = bottom;
      }
      if (top > max_y) {
        max_y = top;
      }
    }

    std::cout << "Total Area: " << total_area << "\n";
    std::cout << "Overall Frame: " << (max_x - min_x) << "x" << (max_y - min_y)
              << " at (" << (max_x + min_x) / 2.0 << ", " 
              << (max_y + min_y) / 2.0 << ")\n\n";
  }

  void scaleAll(Shape** shapes, point_t* centers, size_t count, 
                const point_t& p, double k)
  {
    for (size_t i = 0; i < count; ++i) {
      double dx = (1.0 - k) * (p.x - centers[i].x);
      double dy = (1.0 - k) * (p.y - centers[i].y);

      shapes[i]->scale(k);
      shapes[i]->move(dx, dy);

      centers[i].x += dx;
      centers[i].y += dy;
    }
  }
}

int main()
{
  using namespace boretskii;

  Rectangle rect({0.0, 0.0}, 10.0, 5.0);
  Bubble bubble(3.0, {10.0, 10.0}, {12.0, 12.0});
  
  point_t poly_verts[] = {{-5.0, -5.0}, {5.0, -5.0}, {5.0, 5.0}, {-5.0, 5.0}};
  Polygon poly(poly_verts, 4);

  Shape* shapes[] = {&rect, &bubble, &poly};
  point_t centers[] = {{0.0, 0.0}, {12.0, 12.0}, {0.0, 0.0}};
  size_t count = 3;

  std::cout << "Before scaling:\n";
  printInfo(shapes, count);

  point_t p;
  double k;
  std::cout << "Enter scaling point (x y) and coefficient k: ";
  
  std::cin >> p.x >> p.y >> k;

  if (!std::cin || k <= 0) {
    std::cerr << "Error: invalid scaling parameters.\n";
    return 1;
  }

  scaleAll(shapes, centers, count, p, k);

  std::cout << "\nAfter scaling:\n";
  printInfo(shapes, count);

  return 0;
}