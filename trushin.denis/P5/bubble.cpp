#include "bubble.hpp"
#include <stdexcept>
#include <cmath>
namespace trushin
{
  Bubble::Bubble(double r, point_t necentr, point_t center):
    radius_(r),
    necenter_(necentr),
    center_(center)
  {
    const point_t nc = necenter_;
    const point_t c = center;
    const double eps = 1e-9;
    const double dx = std::fabs(nc.x - c.x);
    const double dy = std::fabs(nc.y - c.y);
    if (r <= 0.0 || (dx <= eps && dy <= eps) || (std::sqrt(dx * dx + dy * dy) > r))
    {
      throw std::invalid_argument("bad parametri");
    }
  }

  double Bubble::getArea() const
  {
    return std::acos(-1.0) * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return rectangle_t{radius_ * 2, radius_ * 2, center_};
  }

  void Bubble::move(point_t p)
  {
    const double dx = necenter_.x - center_.x;
    const double dy = necenter_.y - center_.y;
    necenter_ = p;
    center_.x = p.x - dx;
    center_.y = p.y - dy;
  }

  void Bubble::move(double dx, double dy)
  {
    necenter_.x += dx;
    necenter_.y += dy;
    center_.x += dx;
    center_.y += dy;
  }

  void Bubble::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("bad parametr");
    }
    radius_ *= k;
    const double dx = center_.x - necenter_.x;
    const double dy = center_.y - necenter_.y;
    center_.x = necenter_.x + dx * k;
    center_.y = necenter_.y + dy * k;
  }
}
