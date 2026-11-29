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

void khaustov::printFrameRect(const rectangle_t& frameRect)
{
  std::cout << "Frame rectangle: width = " << frameRect.width << " height = " << frameRect.height
    << " center = (" << frameRect.center.x << ", " << frameRect.center.y << ")\n";
}

khaustov::rectangle_t khaustov::getCommonFrameRect(const rectangle_t* frameRects, size_t count)
{
  if (count == 0) {
    throw std::invalid_argument("No figures");
  }
  
  double xMin = frameRects[0].center.x - frameRects[0].width / 2;
  double xMax = frameRects[0].center.x + frameRects[0].width / 2;

  double yMin = frameRects[0].center.y - frameRects[0].height / 2;
  double yMax = frameRects[0].center.y + frameRects[0].height / 2;

  for (int i = 1; i < count; i++) {
    xMin = khaustov::min(xMin, frameRects[i].center.x - frameRects[i].width / 2);
    xMax = khaustov::max(xMax, frameRects[i].center.x + frameRects[i].width / 2);

    yMin = khaustov::min(yMin, frameRects[i].center.y - frameRects[i].height / 2);
    yMax = khaustov::max(yMax, frameRects[i].center.y + frameRects[i].height / 2);
  }

  rectangle_t frameRect{};
  frameRect.width = xMax - xMin;
  frameRect.height = yMax - yMin;
  frameRect.center = { (xMin + xMax) / 2, (yMin + yMax) / 2 };

  return frameRect;
}

void khaustov::scaleShapes(Shape** figures, size_t count, const point_t& scalePoint, double factor)
{
  if (factor <= 0) {
    throw std::invalid_argument("Incorrect factor");
  }

  for (int i = 0; i < count; i++) {
    if (figures[i] == nullptr) {
      throw std::invalid_argument("No figure");
    }

    const Concave* concave = dynamic_cast< const Concave* >(figures[i]);
    point_t center = { 0,0 };

    if (concave != nullptr) {
      center = concave->getCenter();
    } else {
      center = figures[i]->getFrameRect().center;
    }

    const double dx = scalePoint.x - center.x;
    const double dy = scalePoint.y - center.y;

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
    double sumArea = 0.0;

    for (int i = 0; i < count; i++) {
      if (figures[i] == nullptr) {
        throw std::invalid_argument("No figure");
      }

      const double area = figures[i]->getArea();

      std::cout << "Figure " << i + 1 << ":\n";
      std::cout << "Area: " << figures[i]->getArea() << "\n";

      frameRects[i] = figures[i]->getFrameRect();
      sumArea += area;

      khaustov::printFrameRect(frameRects[i]);
    }

    std::cout << "Summary area: " << sumArea << "\n";
    std::cout << "Common ";
    const rectangle_t commonFrameRect = khaustov::getCommonFrameRect(frameRects, count);

    khaustov::printFrameRect(commonFrameRect);
    std::cout << "\n";
  }
  catch (...) {
    delete[] frameRects;
    throw;
  }

  delete[] frameRects;
}

void khaustov::deleteFigures(Shape** shapes, size_t count)
{
  for (int i = 0; i < count; i++)
  {
    delete shapes[i];
    shapes[i] = nullptr;
  }
}
