#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "polygon.hpp"
#include "rectangle.hpp"
#include "square.hpp"

namespace andreikovets {
  void scaleAroundPoint(Shape* shape, const point_t& scalePoint, double factor)
  {
    const point_t initPos = shape->getFrameRect().pos;
    shape->move(scalePoint);
    const point_t afterPos = shape->getFrameRect().pos;
    shape->scale(factor);
    shape->move((initPos.x - afterPos.x) * factor, (initPos.y - afterPos.y) * factor);
  }

  rectangle_t getSumFrameRect(const Shape* const* shapes, size_t count)
  {
    if ((shapes == nullptr) || (count == 0)) {
      throw std::invalid_argument("Invalid input for getSumFrameRect");
    }
    const rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / 2.0;
    double maxX = first.pos.x + first.width / 2.0;
    double minY = first.pos.y - first.height / 2.0;
    double maxY = first.pos.y + first.height / 2.0;

    for (size_t i = 1; i < count; ++i) {
      const rectangle_t rect = shapes[i]->getFrameRect();
      minX = std::min(minX, rect.pos.x - rect.width / 2.0);
      maxX = std::max(maxX, rect.pos.x + rect.width / 2.0);
      minY = std::min(minY, rect.pos.y - rect.height / 2.0);
      maxY = std::max(maxY, rect.pos.y + rect.height / 2.0);
    }

    const point_t pos{(minX + maxX) / 2.0, (minY + maxY) / 2.0};
    return {maxX - minX, maxY - minY, pos};
  }

  void printShapesInfo(const Shape* const* shapes, size_t count)
  {
    double sumArea = 0.0;
    for (size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      const rectangle_t rect = shapes[i]->getFrameRect();
      sumArea += area;

      std::cout << "Shape " << i + 1 << ":\n";
      std::cout << " -area: " << area << "\n";
      std::cout << "Frame rect " << i + 1 << ":\n";
      std::cout << " -width: " << rect.width << "\n";
      std::cout << " -height: " << rect.height << "\n";
      std::cout << " -pos: (" << rect.pos.x << ", " << rect.pos.y << ")\n";
    }

    const rectangle_t sumRect = getSumFrameRect(shapes, count);
    std::cout << "Sum area: " << sumArea << "\n";
    std::cout << "Sum frame rect:\n";
    std::cout << " -width: " << sumRect.width << "\n";
    std::cout << " -height: " << sumRect.height << "\n";
    std::cout << " -pos: (" << sumRect.pos.x << ", " << sumRect.pos.y << ")\n";
  }

  void clearShapes(Shape** shapes, size_t count)
  {
    if (shapes == nullptr) {
      return;
    }
    for (size_t i = 0; i < count; ++i) {
      delete shapes[i];
      shapes[i] = nullptr;
    }
  }
}

int main()
{
  andreikovets::point_t scalePoint{0.0, 0.0};
  double factor = 0.0;
  std::cout << "Enter scale point (x y) and factor: ";
  if (!(std::cin >> scalePoint.x >> scalePoint.y >> factor)) {
    std::cerr << "Error: invalid input\n";
    return 1;
  }
  const size_t count = 3;
  andreikovets::Shape* shapes[count] = {nullptr, nullptr, nullptr};

  try {
    shapes[0] = new andreikovets::Rectangle(4.0, 2.0, {1.0, 1.0});
    shapes[1] = new andreikovets::Square(3.0, {-2.0, 2.0});

    const andreikovets::point_t vertices[] = {{0.0, 0.0}, {4.0, 0.0}, {2.0, 3.0}};
    const size_t verticesCount = 3;
    shapes[2] = new andreikovets::Polygon(vertices, verticesCount);

    std::cout << "Before scaling:\n";
    andreikovets::printShapesInfo(shapes, count);

    for (size_t i = 0; i < count; ++i) {
      andreikovets::scaleAroundPoint(shapes[i], scalePoint, factor);
    }

    std::cout << "After scaling:\n";
    andreikovets::printShapesInfo(shapes, count);

    andreikovets::clearShapes(shapes, count);
    return 0;
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    andreikovets::clearShapes(shapes, count);
    return 1;
  }
}
