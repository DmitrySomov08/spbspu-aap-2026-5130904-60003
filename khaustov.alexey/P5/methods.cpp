#include "methods.hpp"
#include "shape.hpp"
#include "concave.hpp"

#include <iostream>
#include <stdexcept>

double khaustov::abs(double number)
{
  if (number < 0) {
    return -number;
  } else {
    return number;
  }
}

double khaustov::min(double number1, double number2)
{
  if (number1 < number2) {
    return number1;
  } else {
    return number2;
  }
}

double khaustov::max(double number1, double number2)
{
  if (number1 > number2) {
    return number1;
  } else {
    return number2;
  }
}

char khaustov::getSign(double number)
{
  if (number < 0) {
    return '-';
  }
  if (number > 0) {
    return '+';
  }

  return '0';
}

void khaustov::printFrameRect(const rectangle_t& frame_rect)
{
  std::cout << "Frame rectangle: width = " << frame_rect.width;
  std::cout << " height = " << frame_rect.height;
  std::cout << " center = (" << frame_rect.center.x << ", " << frame_rect.center.y << ")\n";
}

khaustov::rectangle_t khaustov::getCommonFrameRect(const rectangle_t* frame_rects, size_t count)
{
  if (count == 0) {
    throw std::invalid_argument("No figures");
  }

  double xMin = frame_rects[0].center.x - frame_rects[0].width / 2;
  double xMax = frame_rects[0].center.x + frame_rects[0].width / 2;

  double yMin = frame_rects[0].center.y - frame_rects[0].height / 2;
  double yMax = frame_rects[0].center.y + frame_rects[0].height / 2;

  for (size_t i = 1; i < count; i++) {
    xMin = khaustov::min(xMin, frame_rects[i].center.x - frame_rects[i].width / 2);
    xMax = khaustov::max(xMax, frame_rects[i].center.x + frame_rects[i].width / 2);

    yMin = khaustov::min(yMin, frame_rects[i].center.y - frame_rects[i].height / 2);
    yMax = khaustov::max(yMax, frame_rects[i].center.y + frame_rects[i].height / 2);
  }

  rectangle_t frame_rect{};
  frame_rect.width = xMax - xMin;
  frame_rect.height = yMax - yMin;
  frame_rect.center = { (xMin + xMax) / 2, (yMin + yMax) / 2 };

  return frame_rect;
}

void khaustov::scaleShapes(Shape** figures, size_t count, const point_t& scale_point, double factor)
{
  if (factor <= 0) {
    throw std::invalid_argument("Incorrect factor");
  }

  for (size_t i = 0; i < count; i++) {
    if (figures[i] == nullptr) {
      throw std::invalid_argument("No figure");
    }

    const Concave* const concave = dynamic_cast< const Concave* >(figures[i]);
    point_t center = {0, 0};

    if (concave != nullptr) {
      center = concave->getCenter();
    } else {
      center = figures[i]->getFrameRect().center;
    }

    const double dx = scale_point.x - center.x;
    const double dy = scale_point.y - center.y;

    figures[i]->move(dx, dy);
    figures[i]->scale(factor);
    figures[i]->move(-dx * factor, -dy * factor);
  }
}

void khaustov::printInfo(const Shape* const* figures, size_t count)
{
  if (count == 0) {
    throw std::invalid_argument("No figures");
  }

  rectangle_t* const frameRects = new rectangle_t[count];

  try {
    double sum_area = 0.0;

    for (size_t i = 0; i < count; i++) {
      if (figures[i] == nullptr) {
        throw std::invalid_argument("No figure");
      }

      const double area = figures[i]->getArea();

      std::cout << "Figure " << i + 1 << ":\n";
      std::cout << "Area: " << area << "\n";

      frameRects[i] = figures[i]->getFrameRect();
      sum_area += area;

      khaustov::printFrameRect(frameRects[i]);
    }

    std::cout << "Summary area: " << sum_area << "\n";
    std::cout << "Common ";
    const rectangle_t commonFrameRect = khaustov::getCommonFrameRect(frameRects, count);

    khaustov::printFrameRect(commonFrameRect);
    std::cout << "\n";
  } catch (...) {
    delete[] frameRects;
    throw;
  }

  delete[] frameRects;
}

void khaustov::deleteFigures(Shape** shapes, size_t count)
{
  for (size_t i = 0; i < count; i++) {
    delete shapes[i];
    shapes[i] = nullptr;
  }
}
