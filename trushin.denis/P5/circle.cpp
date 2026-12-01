#include "circle.hpp"
#include <stdexcept>
#include <cmath>
namespace trushin
{
  Circle::Circle(double r, point_t center):
    radius_(r),
    center_(center)
  {
    if (r <= 0.0)
    {
      throw std::invalid_argument("bad parametr");
    }
  }

  double Circle::getArea() const
  {
    return std::acos(-1.0) * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    return rectangle_t{radius_ * 2, radius_ * 2, center_};
  }

  void Circle::move(point_t p)
  {
    center_ = p;
  }

  void Circle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Circle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("bad parametr");
    }
    radius_ *= k;
  }
}
