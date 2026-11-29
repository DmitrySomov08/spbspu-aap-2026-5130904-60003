//
// Created by Светослав Полохов on 29.11.2026.
//

#ifndef SQUARE_HPP
#define SQUARE_HPP
#include "rectangle.hpp"
namespace polohov {
class Square : public Rectangle {
public:
  Square(const point_t &pos, double side);
};
} // namespace polohov
#endif
