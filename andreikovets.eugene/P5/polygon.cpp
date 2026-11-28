#include "polygon.hpp"

#include <algorithm>
#include <stdexcept>

andreikovets::Polygon::Polygon(const point_t* vertex, size_t count):
  vertex_(nullptr),
  count_(count)
{
  if ((count_ < 3) || (vertex == nullptr)) {
    throw std::invalid_argument("Polygon must have more than 2 vertices");
  }
  vertex_ = new point_t[count_];
  for (size_t i = 0; i < count_; ++i) {
    vertex_[i] = vertex[i];
  }
  if (getArea() <= 0.0) {
    delete[] vertex_;
    throw std::invalid_argument("Polygon area must be positive");
  }
}

andreikovets::Polygon::Polygon(const Polygon& other):
  vertex_(nullptr),
  count_(other.count_)
{
  vertex_ = new point_t[count_];
  for (size_t i = 0; i < count_; ++i) {
    vertex_[i] = other.vertex_[i];
  }
}

andreikovets::Polygon::Polygon(Polygon&& other) noexcept:
  vertex_(other.vertex_),
  count_(other.count_)
{
  other.vertex_ = nullptr;
  other.count_ = 0;
}

andreikovets::Polygon& andreikovets::Polygon::operator=(const Polygon& other)
{
  if (this == &other) {
    return *this;
  }
  point_t* newVertex = new point_t[other.count_];
  for (size_t i = 0; i < other.count_; ++i) {
    newVertex[i] = other.vertex_[i];
  }
  delete[] vertex_;
  vertex_ = newVertex;
  count_ = other.count_;
  return *this;
}

andreikovets::Polygon& andreikovets::Polygon::operator=(Polygon&& other) noexcept
{
  if (this == &other) {
    return *this;
  }
  delete[] vertex_;
  vertex_ = other.vertex_;
  count_ = other.count_;
  other.vertex_ = nullptr;
  other.count_ = 0;
  return *this;
}

andreikovets::Polygon::~Polygon()
{
  delete[] vertex_;
}

double andreikovets::Polygon::getArea() const
{
  double area = 0.0;
  for (size_t i = 0; i < count_; ++i) {
    const size_t j = (i + 1) % count_;
    area += vertex_[i].x * vertex_[j].y;
    area -= vertex_[i].y * vertex_[j].x;
  }
  if (area < 0.0) {
    return area / -2.0;
  }
  return area / 2.0;
}

andreikovets::rectangle_t andreikovets::Polygon::getFrameRect() const
{
  double maxX = vertex_[0].x;
  double maxY = vertex_[0].y;
  double minX = vertex_[0].x;
  double minY = vertex_[0].y;
  for (size_t i = 1; i < count_; ++i) {
    minX = std::min(minX, vertex_[i].x);
    maxX = std::max(maxX, vertex_[i].x);
    minY = std::min(minY, vertex_[i].y);
    maxY = std::max(maxY, vertex_[i].y);
  }
  const point_t rectPos{(minX + maxX) / 2.0, (minY + maxY) / 2.0};
  return {maxX - minX, maxY - minY, rectPos};
}

void andreikovets::Polygon::move(double addX, double addY)
{
  for (size_t i = 0; i < count_; ++i) {
    vertex_[i].x += addX;
    vertex_[i].y += addY;
  }
}

andreikovets::point_t andreikovets::Polygon::getPos() const
{
  double signArea = 0.0;
  double px = 0.0;
  double py = 0.0;
  for (size_t i = 0; i < count_; ++i) {
    const size_t j = (i + 1) % count_;
    const double temp = (vertex_[i].x * vertex_[j].y) - (vertex_[j].x * vertex_[i].y);
    signArea += temp;
    px += (vertex_[i].x + vertex_[j].x) * temp;
    py += (vertex_[i].y + vertex_[j].y) * temp;
  }
  return {px / (3.0 * signArea), py / (3.0 * signArea)};
}

void andreikovets::Polygon::move(const point_t& newPos)
{
  const point_t currentPos = getPos();
  const double dx = newPos.x - currentPos.x;
  const double dy = newPos.y - currentPos.y;
  move(dx, dy);
}

void andreikovets::Polygon::scaleShape(double factor)
{
  const point_t pos = getPos();
  for (size_t i = 0; i < count_; ++i) {
    vertex_[i].x = pos.x + (vertex_[i].x - pos.x) * factor;
    vertex_[i].y = pos.y + (vertex_[i].y - pos.y) * factor;
  }
}
