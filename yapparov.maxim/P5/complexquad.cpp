#include "complexquad.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace yapparov
{
  const int ver_count = 4;
  const double two = 2.0;
  Complexquad::Complexquad(const point_t& a, const point_t& b, const point_t& c, const point_t& d):
    ver_{a, b, c, d}
  {
    const double side_a = (d.x - c.x) * (a.y - c.y) - (d.y - c.y) * (a.x - c.x);
    const double side_b = (d.x - c.x) * (b.y - c.y) - (d.y - c.y) * (b.x - c.x);
    const double side_c = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    const double side_d = (b.x - a.x) * (d.y - a.y) - (b.y - a.y) * (d.x - a.x);
    if (side_a * side_b >= 0.0 || side_c * side_d >= 0.0)
    {
      throw std::invalid_argument("sides ab and cd must intersect");
    }
    const double t = side_a / (side_a - side_b);
    cent_.x = a.x + (b.x - a.x) * t;
    cent_.y = a.y + (b.y - a.y) * t;
  }

  double Complexquad::getArea() const
  {
    const double first
        = std::abs((ver_[1].x - cent_.x) * (ver_[2].y - cent_.y) - (ver_[1].y - cent_.y) * (ver_[2].x - cent_.x));
    const double second
        = std::abs((ver_[3].x - cent_.x) * (ver_[0].y - cent_.y) - (ver_[3].y - cent_.y) * (ver_[0].x - cent_.x));
    return (first + second) / two;
  }

  rectangle_t Complexquad::getFrameRect() const
  {
    double min_x = ver_[0].x;
    double max_x = ver_[0].x;
    double min_y = ver_[0].y;
    double max_y = ver_[0].y;
    for (int i = 1; i < ver_count; i++)
    {
      min_x = std::min(min_x, ver_[i].x);
      max_x = std::max(max_x, ver_[i].x);
      min_y = std::min(min_y, ver_[i].y);
      max_y = std::max(max_y, ver_[i].y);
    }
    point_t center;
    center.x = (min_x + max_x) / two;
    center.y = (min_y + max_y) / two;
    rectangle_t res;
    res.width = max_x - min_x;
    res.height = max_y - min_y;
    res.pos = center;
    return res;
  }

  void Complexquad::move(const point_t& p)
  {
    move(p.x - cent_.x, p.y - cent_.y);
  }

  void Complexquad::move(double x, double y)
  {
    for (int i = 0; i < ver_count; i++)
    {
      ver_[i].x += x;
      ver_[i].y += y;
    }
    cent_.x += x;
    cent_.y += y;
  }

  void Complexquad::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("invalid scale");
    }
    for (int i = 0; i < ver_count; i++)
    {
      ver_[i].x = cent_.x + (ver_[i].x - cent_.x) * k;
      ver_[i].y = cent_.y + (ver_[i].y - cent_.y) * k;
    }
  }
}
