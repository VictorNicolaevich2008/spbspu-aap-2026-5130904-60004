#include "polygon.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace yapparov
{
  const double two = 2.0;
  const double cent_del = 3.0;
  const int min_ver_count = 3;

  Polygon::Polygon(const point_t* ver, int size)
  {
    if (ver == nullptr || size < min_ver_count)
    {
      throw std::invalid_argument("invalid polygon");
    }
    double sum = 0.0;
    double sum_x = 0.0;
    double sum_y = 0.0;
    for (int i = 0; i < size; i++)
    {
      const point_t& a = ver[i];
      const point_t& b = ver[(i + 1) % size];
      const double p = a.x * b.y - b.x * a.y;
      sum += p;
      sum_x += (a.x + b.x) * p;
      sum_y += (a.y + b.y) * p;
    }
    if (sum == 0.0)
    {
      throw std::invalid_argument("zero sum");
    }
    size_ = size;
    ver_ = new point_t[size_];
    for (int i = 0; i < size_; i++)
    {
      ver_[i] = ver[i];
    }
    cent_.x = sum_x / (cent_del * sum);
    cent_.y = sum_y / (cent_del * sum);
  }

  Polygon::Polygon(const Polygon& p):
    cent_(p.cent_),
    ver_(new point_t[p.size_]),
    size_(p.size_)
  {
    for (int i = 0; i < size_; i++)
    {
      ver_[i] = p.ver_[i];
    }
  }

  Polygon::Polygon(Polygon&& p) noexcept:
    cent_(p.cent_),
    ver_(p.ver_),
    size_(p.size_)
  {
    p.ver_ = nullptr;
    p.size_ = 0;
  }

  Polygon::~Polygon()
  {
    delete[] ver_;
  }

  Polygon& Polygon::operator=(const Polygon& p)
  {
    if (this != &p)
    {
      point_t* const new_ver = new point_t[p.size_];
      for (int i = 0; i < p.size_; i++)
      {
        new_ver[i] = p.ver_[i];
      }
      delete[] ver_;
      ver_ = new_ver;
      size_ = p.size_;
      cent_ = p.cent_;
    }
    return *this;
  }

  Polygon& Polygon::operator=(Polygon&& p) noexcept
  {
    if (this != &p)
    {
      delete[] ver_;
      ver_ = p.ver_;
      size_ = p.size_;
      cent_ = p.cent_;
      p.ver_ = nullptr;
      p.size_ = 0;
    }
    return *this;
  }

  double Polygon::getArea() const
  {
    double sum = 0.0;
    for (int i = 0; i < size_; i++)
    {
      const point_t& a = ver_[i];
      const point_t& b = ver_[(i + 1) % size_];
      sum += a.x * b.y - b.x * a.y;
    }
    return std::abs(sum) / two;
  }

  rectangle_t Polygon::getFrameRect() const
  {
    double min_x = ver_[0].x;
    double max_x = ver_[0].x;
    double min_y = ver_[0].y;
    double max_y = ver_[0].y;
    for (int i = 1; i < size_; ++i)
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

  void Polygon::move(const point_t& p)
  {
    move(p.x - cent_.x, p.y - cent_.y);
  }

  void Polygon::move(double x, double y)
  {
    for (int i = 0; i < size_; i++)
    {
      ver_[i].x += x;
      ver_[i].y += y;
    }
    cent_.x += x;
    cent_.y += y;
  }

  void Polygon::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("invalid scale");
    }
    for (int i = 0; i < size_; i++)
    {
      ver_[i].x = cent_.x + (ver_[i].x - cent_.x) * k;
      ver_[i].y = cent_.y + (ver_[i].y - cent_.y) * k;
    }
  }
}
