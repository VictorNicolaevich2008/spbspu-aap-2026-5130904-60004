#include "xsquare.hpp"

#include <cmath>
#include <stdexcept>

namespace skiruta
{
  XSquare::XSquare(double side, point_t position):
    side_(side),
    position_(position)
  {}

  double XSquare::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t XSquare::getFrameRect() const
  {
    constexpr double DIAGONAL_COEFFICIENT = 2.0;
    const double frameSide = side_ * std::sqrt(DIAGONAL_COEFFICIENT);
    return rectangle_t{frameSide, frameSide, position_};
  }

  void XSquare::move(point_t p)
  {
    position_ = p;
  }

  void XSquare::move(double dx, double dy)
  {
    position_.x += dx;
    position_.y += dy;
  }

  void XSquare::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("factor must be positive");
    }

    side_ *= factor;
  }
}
