#include <cstddef>
#include <iostream>
#include <utility>

#include "base-types.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "bubble.hpp"
#include "polygon.hpp"

namespace boretskii {
  constexpr int invalidInputCode = 1;

  static void printInfo(const Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;

    const rectangle_t first_frame = shapes[0]->getFrameRect();
    double min_x = first_frame.pos.x - first_frame.width / 2.0;
    double max_x = first_frame.pos.x + first_frame.width / 2.0;
    double min_y = first_frame.pos.y - first_frame.height / 2.0;
    double max_y = first_frame.pos.y + first_frame.height / 2.0;

    for (std::size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();

      total_area += area;

      std::cout << "Shape " << (i + 1) << " Area: " << area << "\n";
      std::cout << "Frame: " << frame.width << "x" << frame.height;
      std::cout << " at (" << frame.pos.x << ", " << frame.pos.y << ")\n";

      const double left = frame.pos.x - frame.width / 2.0;
      const double right = frame.pos.x + frame.width / 2.0;
      const double bottom = frame.pos.y - frame.height / 2.0;
      const double top = frame.pos.y + frame.height / 2.0;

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
    std::cout << "Overall Frame: " << (max_x - min_x) << "x" << (max_y - min_y);
    std::cout << " at (" << (max_x + min_x) / 2.0 << ", " << (max_y + min_y) / 2.0 << ")\n\n";
  }

  static void scaleAll(Shape* const* shapes, point_t* centers, std::size_t count, const point_t& p, double k)
  {
    for (std::size_t i = 0; i < count; ++i) {
      const double dx = (1.0 - k) * (p.x - centers[i].x);
      const double dy = (1.0 - k) * (p.y - centers[i].y);

      shapes[i]->scale(k);
      shapes[i]->move(dx, dy);

      centers[i].x += dx;
      centers[i].y += dy;
    }
  }
}

int main()
{
  boretskii::Rectangle rect({0.0, 0.0}, 10.0, 5.0);
  boretskii::Bubble bubble(3.0, {10.0, 10.0}, {12.0, 12.0});

  const boretskii::point_t poly_verts[] = {{-5.0, -5.0}, {5.0, -5.0}, {5.0, 5.0}, {-5.0, 5.0}};
  const std::size_t poly_verts_count = sizeof(poly_verts) / sizeof(poly_verts[0]);
  boretskii::Polygon source_poly(poly_verts, poly_verts_count);
  boretskii::Polygon copied_poly(source_poly);
  boretskii::Polygon poly(std::move(copied_poly));

  boretskii::Shape* shapes[] = {&rect, &bubble, &poly};
  boretskii::point_t centers[] = {{0.0, 0.0}, {12.0, 12.0}, {0.0, 0.0}};
  const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

  std::cout << "Before scaling:\n";
  boretskii::printInfo(shapes, count);

  boretskii::point_t p = {0.0, 0.0};
  double k = 0.0;
  std::cout << "Enter scaling point (x y) and coefficient k: ";

  std::cin >> p.x >> p.y >> k;

  if (!std::cin || k <= 0) {
    std::cerr << "Error: invalid scaling parameters.\n";
    return boretskii::invalidInputCode;
  }

  boretskii::scaleAll(shapes, centers, count, p, k);

  std::cout << "\nAfter scaling:\n";
  boretskii::printInfo(shapes, count);

  return 0;
}
