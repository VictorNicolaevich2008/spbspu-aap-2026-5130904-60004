#include "functions.hpp"
#include "../common/shape.hpp"

using namespace kibirev;
void kibirev::isotropPoint(CompositeShape &shape, point_t p, double k)
{
  for (size_t i = 0; i < shape.size(); ++i)
  {
    Shape *item = shape.get(i);
    const double x0 = item->center.x;
    const double y0 = item->center.y;
    item->move({x0 + (x0 - p.x) * (k - 1), y0 + (y0 - p.y) * (k - 1)});
    item->scale(k);
  }
}

void kibirev::sumArea(CompositeShape &shape)
{
  double area = 0.0;
  for (size_t i = 0; i < shape.size(); ++i)
  {
    area += shape.at(i)->getArea();
  }
  std::cout << area << '\n';
}

rectangle_t kibirev::getTotalFrame(CompositeShape &shape)
{
  if (shape.size() == 0)
  {
    return {{0.0, 0.0}, 0.0, 0.0};
  }

  rectangle_t r = shape.at(0)->getFrameRect();
  double min_x = r.pos.x - r.width / 2;
  double max_x = r.pos.x + r.width / 2;
  double min_y = r.pos.y - r.height / 2;
  double max_y = r.pos.y + r.height / 2;

  for (size_t i = 1; i < shape.size(); ++i)
  {
    r = shape.at(i)->getFrameRect();
    min_x = std::min(min_x, r.pos.x - r.width / 2);
    max_x = std::max(max_x, r.pos.x + r.width / 2);
    min_y = std::min(min_y, r.pos.y - r.height / 2);
    max_y = std::max(max_y, r.pos.y + r.height / 2);
  }
  return {{(min_x + max_x) / 2, (min_y + max_y) / 2}, max_x - min_x, max_y - min_y};
}

void kibirev::getInfo(CompositeShape &shape)
{
  for (size_t i = 0; i < shape.size(); ++i)
  {
    std::cout << shape.at(i)->getArea() << '\n';
  }
  sumArea(shape);
  for (size_t i = 0; i < shape.size(); ++i)
  {
    const rectangle_t frame = shape.at(i)->getFrameRect();
    std::cout << "(" << frame.pos.x << ", " << frame.pos.y << ") " << frame.width << " " << frame.height << '\n';
  }
  const rectangle_t total_frame = getTotalFrame(shape);
  std::cout << "(" << total_frame.pos.x << ", " << total_frame.pos.y << ") " << total_frame.width << " "
            << total_frame.height << '\n';
}
