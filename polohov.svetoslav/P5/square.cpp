//
// Created by Светослав Полохов on 29.11.2026.
//
#include "square.hpp"
polohov::Square::Square(const point_t &pos, double side)
    : Rectangle(rectangle_t{side, side, pos}) {}
