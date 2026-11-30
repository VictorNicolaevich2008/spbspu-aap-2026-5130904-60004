#include "rectangle.hpp"
#include <stdexcept>

chervov::Rectangle::Rectangle(double width, double height, const point_t &pos):
  rect_{width, height, pos}
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("Rectangle dimensions must be positive");
  }
}

chervov::Rectangle::Rectangle(const rectangle_t &rect):
  Rectangle(rect.width, rect.height, rect.pos)
{}

double chervov::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

chervov::rectangle_t chervov::Rectangle::getFrameRect() const
{
  return rect_;
}

void chervov::Rectangle::move(const point_t &pos)
{
  rect_.pos = pos;
}

void chervov::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void chervov::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor mush be positive");
  }

  rect_.width *= factor;
  rect_.height *= factor;
}
