#include "square.hpp"

#include <stdexcept>

namespace skiruta
{
  Square::Square(double side, point_t position):
    side_(side),
    position_(position)
  {}

  double Square::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Square::getFrameRect() const
  {
    return rectangle_t{side_, side_, position_};
  }

  void Square::move(point_t p)
  {
    position_ = p;
  }

  void Square::move(double dx, double dy)
  {
    position_.x += dx;
    position_.y += dy;
  }

  void Square::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("factor must be positive");
    }

    side_ *= factor;
  }
}
