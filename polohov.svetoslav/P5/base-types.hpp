//
// Created by Светослав Полохов on 29.11.2026.
//

#ifndef BASE_TYPES_HPP
#define BASE_TYPES_HPP
namespace polohov {
struct point_t {
  double x;
  double y;
};

struct rectangle_t {
  double width;
  double height;
  point_t pos;
};
} // namespace polohov
#endif
