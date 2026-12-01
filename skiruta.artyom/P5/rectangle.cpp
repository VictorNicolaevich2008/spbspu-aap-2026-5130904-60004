#include "rectangle.hpp"

#include <stdexcept>

namespace skiruta
{
  Rectangle::Rectangle(double width, double height, point_t position):
    width_(width),
    height_(height),
    position_(position)
  {}

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_t{width_, height_, position_};
  }

  void Rectangle::move(point_t p)
  {
    position_ = p;
  }

  void Rectangle::move(double dx, double dy)
  {
    position_.x += dx;
    position_.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("factor must be positive");
    }

    width_ *= factor;
    height_ *= factor;
  }
}
