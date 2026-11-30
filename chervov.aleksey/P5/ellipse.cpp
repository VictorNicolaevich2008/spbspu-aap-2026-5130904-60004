#include "ellipse.hpp"
#include <cmath>
#include <stdexcept>

chervov::Ellipse::Ellipse(double radius_x, double radius_y, const point_t &pos):
  radius_x_(radius_x),
  radius_y_(radius_y),
  pos_(pos)
{
  if (radius_x <= 0.0 || radius_y <= 0.0)
  {
    throw std::invalid_argument("Not correct ellipse radius");
  }
}

double chervov::Ellipse::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * radius_x_ * radius_y_;
}

chervov::rectangle_t chervov::Ellipse::getFrameRect() const
{
  const double diameterFactor = 2.0;
  return {diameterFactor * radius_x_, diameterFactor * radius_y_, pos_};
}

void chervov::Ellipse::move(const point_t &pos)
{
  pos_ = pos;
}

void chervov::Ellipse::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void chervov::Ellipse::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  radius_x_ *= factor;
  radius_y_ *= factor;
}
