#include "rubber.hpp"
#include <cmath>
#include <stdexcept>

chervov::Rubber::Rubber(double inner_radius, const point_t &inner_pos, double outer_radius, const point_t &outer_pos):
  inner_radius_(inner_radius),
  outer_radius_(outer_radius),
  pos_(inner_pos),
  offset_{outer_pos.x - inner_pos.x, outer_pos.y - inner_pos.y}
{
  if (inner_radius <= 0.0 || outer_radius <= inner_radius)
  {
    throw std::invalid_argument("Not correct innerRadius or outerRadius");
  }

  const double dist = std::hypot(offset_.x, offset_.y);

  if (dist == 0.0)
  {
    throw std::invalid_argument("Rubber not can be concentric");
  }
  if (dist + inner_radius > outer_radius)
  {
    throw std::invalid_argument("Inner circle must lie inside the outer one");
  }
}

double chervov::Rubber::getArea() const
{
  return std::acos(-1.0) * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}

chervov::rectangle_t chervov::Rubber::getFrameRect() const
{
  const double diameterFactor = 2.0;
  return {diameterFactor * outer_radius_, diameterFactor * outer_radius_, {pos_.x + offset_.x, pos_.y + offset_.y}};
}

void chervov::Rubber::move(const point_t &pos)
{
  pos_ = pos;
}

void chervov::Rubber::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void chervov::Rubber::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  inner_radius_ *= factor;
  outer_radius_ *= factor;
  offset_.x *= factor;
  offset_.y *= factor;
}
