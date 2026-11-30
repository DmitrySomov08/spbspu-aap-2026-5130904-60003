#include "polygon.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <new>
#include <stdexcept>

namespace
{
  constexpr double half = 2.0;

  bool isDegenerate(const boretskii::point_t* vertices, std::size_t count)
  {
    const long double origin_x = vertices[0].x;
    const long double origin_y = vertices[0].y;

    long double min_x = 0.0;
    long double max_x = 0.0;
    long double min_y = 0.0;
    long double max_y = 0.0;
    long double twice_area = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      const std::size_t j = (i + 1) % count;

      const long double x1 = static_cast<long double>(vertices[i].x) - origin_x;
      const long double y1 = static_cast<long double>(vertices[i].y) - origin_y;
      const long double x2 = static_cast<long double>(vertices[j].x) - origin_x;
      const long double y2 = static_cast<long double>(vertices[j].y) - origin_y;

      twice_area += x1 * y2 - x2 * y1;

      min_x = std::min(min_x, x1);
      max_x = std::max(max_x, x1);
      min_y = std::min(min_y, y1);
      max_y = std::max(max_y, y1);
    }

    const long double scale = std::max(max_x - min_x, max_y - min_y);
    const long double tolerance = std::numeric_limits<double>::epsilon()
      * scale * scale * count;

    return std::abs(twice_area) <= tolerance;
  }
}

namespace boretskii
{
  Polygon::Polygon(const Polygon& other):
    vertices_(nullptr),
    vertices_count_(other.vertices_count_)
  {
    try
    {
      vertices_ = new point_t[vertices_count_];
      for (std::size_t i = 0; i < vertices_count_; ++i)
      {
        vertices_[i] = other.vertices_[i];
      }
    }
    catch (...)
    {
      delete[] vertices_;
      throw;
    }
  }

  Polygon::Polygon(Polygon&& other) noexcept:
    vertices_(other.vertices_),
    vertices_count_(other.vertices_count_)
  {
    other.vertices_ = nullptr;
    other.vertices_count_ = 0;
  }

  Polygon::Polygon(const point_t* vertices, std::size_t vertices_count):
    vertices_(nullptr),
    vertices_count_(vertices_count)
  {
    if (vertices == nullptr || vertices_count_ < 3)
    {
      throw std::invalid_argument("ERROR");
    }

    if (isDegenerate(vertices, vertices_count_))
    {
      throw std::invalid_argument("ERROR");
    }

    try
    {
      vertices_ = new point_t[vertices_count_];
      for (std::size_t i = 0; i < vertices_count_; ++i)
      {
        vertices_[i] = vertices[i];
      }
    }
    catch (...)
    {
      delete[] vertices_;
      throw;
    }
  }

  Polygon::~Polygon()
  {
    delete[] vertices_;
  }

  Polygon& Polygon::operator=(const Polygon& other)
  {
    if (this != &other)
    {
      point_t* new_vertices = nullptr;

      try
      {
        new_vertices = new point_t[other.vertices_count_];
        for (std::size_t i = 0; i < other.vertices_count_; ++i)
        {
          new_vertices[i] = other.vertices_[i];
        }
      }
      catch (...)
      {
        delete[] new_vertices;
        throw;
      }

      delete[] vertices_;
      vertices_ = new_vertices;
      vertices_count_ = other.vertices_count_;
    }

    return *this;
  }

  Polygon& Polygon::operator=(Polygon&& other) noexcept
  {
    if (this != &other)
    {
      delete[] vertices_;

      vertices_ = other.vertices_;
      vertices_count_ = other.vertices_count_;

      other.vertices_ = nullptr;
      other.vertices_count_ = 0;
    }

    return *this;
  }

  double Polygon::getArea() const
  {
    double area = 0.0;

    for (std::size_t i = 0; i < vertices_count_; ++i)
    {
      const std::size_t j = (i + 1) % vertices_count_;
      area += vertices_[i].x * vertices_[j].y
        - vertices_[j].x * vertices_[i].y;
    }

    return std::abs(area) / half;
  }

  rectangle_t Polygon::getFrameRect() const
  {
    if (vertices_count_ == 0)
    {
      throw std::logic_error("Empty polygon");
    }

    double min_x = vertices_[0].x;
    double max_x = vertices_[0].x;
    double min_y = vertices_[0].y;
    double max_y = vertices_[0].y;

    for (std::size_t i = 1; i < vertices_count_; ++i)
    {
      min_x = std::min(min_x, vertices_[i].x);
      max_x = std::max(max_x, vertices_[i].x);
      min_y = std::min(min_y, vertices_[i].y);
      max_y = std::max(max_y, vertices_[i].y);
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const point_t pos = {
      (max_x + min_x) / half,
      (max_y + min_y) / half
    };

    return {width, height, pos};
  }

  void Polygon::move(const point_t& point)
  {
    const point_t frame_center = getFrameRect().pos;
    const double dx = point.x - frame_center.x;
    const double dy = point.y - frame_center.y;

    move(dx, dy);
  }

  void Polygon::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < vertices_count_; ++i)
    {
      vertices_[i].x += dx;
      vertices_[i].y += dy;
    }
  }

  void Polygon::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("ERROR");
    }

    const point_t frame_center = getFrameRect().pos;

    for (std::size_t i = 0; i < vertices_count_; ++i)
    {
      vertices_[i].x = frame_center.x
        + k * (vertices_[i].x - frame_center.x);

      vertices_[i].y = frame_center.y
        + k * (vertices_[i].y - frame_center.y);
    }
  }
}
