#include "square.hpp"
polohov::Square::Square(const point_t &pos, double side)
    : Rectangle(rectangle_t{side, side, pos}) {}
