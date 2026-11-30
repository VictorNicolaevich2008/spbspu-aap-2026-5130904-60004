#include "rectangle.hpp"
#include <stdexcept>
namespace trushin
{
  Rectangle::Rectangle(double w, double h, point_t center):
    width_(w),
    height_(h),
    center_(center)
  {
    if (w <= 0.0 || h <= 0.0)
    {
      throw std::invalid_argument("bad parametri");
    }
  }
  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_t{width_, height_, center_};
  }

  void Rectangle::move(point_t p)
  {
    center_ = p;
  }

  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("bad parametr");
    }
    width_ *= k;
    height_ *= k;
  }
}
