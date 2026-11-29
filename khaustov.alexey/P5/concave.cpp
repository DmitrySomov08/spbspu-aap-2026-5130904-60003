#include "concave.hpp"
#include "methods.hpp"

#include <stdexcept>

namespace khaustov {
  Concave::Concave(const point_t& p1, const point_t& p2, const point_t& p3, const point_t& p4) {
    points_[0] = p1;
    points_[1] = p2;
    points_[2] = p3;
    points_[3] = p4;

    getCenter();
  }

  double Concave::getArea() const 
  {
    double area = points_[3].x * points_[0].y - points_[0].x * points_[3].y;
    for (int i = 0; i < 3; i++) {
      area += points_[i].x * points_[i + 1].y - points_[i + 1].x * points_[i].y;
    }
    area = khaustov::abs(area) / 2;
    return area;
  }

  rectangle_t Concave::getFrameRect() const
  {
    double xMin = points_[0].x;
    double xMax = points_[0].x;

    double yMin = points_[0].y;
    double yMax = points_[0].y;

    for (int i = 0; i < pointsCount_; i++) {
      xMin = khaustov::min(xMin, points_[i].x);
      xMax = khaustov::max(xMax, points_[i].x);

      yMin = khaustov::min(yMin, points_[i].y);
      yMax = khaustov::max(yMax, points_[i].y);
    }

    const double width = xMax - xMin;
    const double height = yMax - yMin;

    const point_t center = { (xMin + xMax) / 2 , (yMin + yMax) / 2 };

    rectangle_t frameRect = { width , height , center };

    return frameRect;
  }

  point_t Concave::getCenter() const
  {
    point_t center{};
    char turns[pointsCount_]{};

    for (int i = 0; i < pointsCount_; i++) {
      const point_t& p1 = points_[(i + pointsCount_ - 1) % pointsCount_];
      const point_t& p2 = points_[i];
      const point_t& p3 = points_[(i + 1) % pointsCount_];

      const double vectProd = (p2.x - p1.x) * (p3.y - p2.y) - (p2.y - p1.y) * (p3.x - p2.x);
      turns[i] = khaustov::getSign(vectProd);
    }

    int countOfPluses = 0;
    int countOfMinuses = 0;
    for (int i = 0; i < pointsCount_; i++) {
      if (turns[i] == '+') {
        countOfPluses++;
      }
      else if (turns[i] == '-') {
        countOfMinuses++;
      }
    }

    if (countOfPluses == 1 && countOfMinuses == 3) {
      for (int i = 0; i < 4; i++) {
        if (turns[i] == '+') {
          center = points_[i];
          break;
        }
      }
    } else if (countOfMinuses == 1 && countOfPluses == 3) {
      for (int i = 0; i < 4; i++) {
        if (turns[i] == '-') {
          center = points_[i];
          break;
        }
      }
    } else {
      throw std::invalid_argument("Incorrect data");
    }

    return center;
  }

  void Concave::move(const point_t& point)
  {
    const point_t center = getCenter();

    const double dx = point.x - center.x;
    const double dy = point.y - center.y;

    move(dx, dy);
  }

  void Concave::move(double dx, double dy)
  {
    for (int i = 0; i < pointsCount_; i++) {
      points_[i].x += dx;
      points_[i].y += dy;
    }
  }

  void Concave::scale(double factor)
  {
    if (factor <= 0) {
      throw std::invalid_argument("Incorrect factor");
    }

    const point_t center = getCenter();

    for (int i = 0; i < pointsCount_; i++) {
      points_[i].x = center.x + (points_[i].x - center.x) * factor;
      points_[i].y = center.y + (points_[i].y - center.y) * factor;
    }
  }
}
