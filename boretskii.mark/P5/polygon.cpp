#include "polygon.hpp"
#include <stdexcept>
#include <cmath>
#include <utility>

namespace boretskii {
  void Polygon::updateCenter() {
    double sum_x = 0.0;
    double sum_y = 0.0;
    for (size_t i = 0; i < count_; ++i) {
      sum_x += vertices_[i].x;
      sum_y += vertices_[i].y;
    }
    center_.x = sum_x / count_;
    center_.y = sum_y / count_;
  }

  Polygon::Polygon(const point_t *vertices, size_t count)
      : vertices_(nullptr), count_(count), center_{0.0, 0.0} {
    if (count_ < 3) {
      throw std::invalid_argument("Polygon must have at least 3 vertices");
    }
    vertices_ = new point_t[count_];
    for (size_t i = 0; i < count_; ++i) {
      vertices_[i] = vertices[i];
    }
    updateCenter();
  }

  Polygon::Polygon(const Polygon &other)
      : vertices_(nullptr), count_(other.count_), center_(other.center_) {
    vertices_ = new point_t[count_];
    for (size_t i = 0; i < count_; ++i) {
      vertices_[i] = other.vertices_[i];
    }
  }

  Polygon::Polygon(Polygon &&other) noexcept
      : vertices_(other.vertices_), count_(other.count_), center_(other.center_) {
    other.vertices_ = nullptr;
    other.count_ = 0;
    other.center_ = {0.0, 0.0};
  }

  Polygon::~Polygon() {
    delete[] vertices_;
  }

  Polygon &Polygon::operator=(const Polygon &other) {
    if (this == &other) {
      return *this;
    }
    point_t *new_vertices = new point_t[other.count_];
    for (size_t i = 0; i < other.count_; ++i) {
      new_vertices[i] = other.vertices_[i];
    }
    delete[] vertices_;
    vertices_ = new_vertices;
    count_ = other.count_;
    center_ = other.center_;
    return *this;
  }

  Polygon &Polygon::operator=(Polygon &&other) noexcept {
    if (this == &other) {
      return *this;
    }
    delete[] vertices_;
    vertices_ = other.vertices_;
    count_ = other.count_;
    center_ = other.center_;
    other.vertices_ = nullptr;
    other.count_ = 0;
    other.center_ = {0.0, 0.0};
    return *this;
  }

  double Polygon::getArea() const {
    double area = 0.0;
    for (size_t i = 0; i < count_; ++i) {
      size_t j = (i + 1) % count_;
      area += vertices_[i].x * vertices_[j].y - vertices_[j].x * vertices_[i].y;
    }
    return std::abs(area) / 2.0;
  }

  rectangle_t Polygon::getFrameRect() const {
    double min_x = vertices_[0].x;
    double max_x = vertices_[0].x;
    double min_y = vertices_[0].y;
    double max_y = vertices_[0].y;

    for (size_t i = 1; i < count_; ++i) {
      if (vertices_[i].x < min_x) {
        min_x = vertices_[i].x;
      }
      if (vertices_[i].x > max_x) {
        max_x = vertices_[i].x;
      }
      if (vertices_[i].y < min_y) {
        min_y = vertices_[i].y;
      }
      if (vertices_[i].y > max_y) {
        max_y = vertices_[i].y;
      }
    }

    return {
      max_x - min_x, 
      max_y - min_y, 
      {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0}
    };
  }

  void Polygon::move(const point_t &pos) {
    move(pos.x - center_.x, pos.y - center_.y);
  }

  void Polygon::move(double dx, double dy) {
    for (size_t i = 0; i < count_; ++i) {
      vertices_[i].x += dx;
      vertices_[i].y += dy;
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Polygon::scale(double factor) {
    if (factor <= 0.0) {
      throw std::invalid_argument("Invalid scale factor");
    }
    for (size_t i = 0; i < count_; ++i) {
      vertices_[i].x = center_.x + factor * (vertices_[i].x - center_.x);
      vertices_[i].y = center_.y + factor * (vertices_[i].y - center_.y);
    }
  }
}
