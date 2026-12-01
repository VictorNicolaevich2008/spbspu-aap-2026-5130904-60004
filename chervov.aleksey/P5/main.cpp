#include "base-types.hpp"
#include "ellipse.hpp"
#include "rectangle.hpp"
#include "rubber.hpp"
#include "shape.hpp"
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace chervov
{
  void printShapes(chervov::Shape **shapes, size_t count);
  void printFrame(const rectangle_t &rect);
  void scaleShapes(chervov::Shape **shapes, size_t count, const point_t &point, double factor);
  void deleteShapes(chervov::Shape **shapes, size_t count);
}
int main()
{
  const size_t array_size = 3;
  const double rect_width = 4.0;
  const double rect_height = 2.0;
  const chervov::point_t rect_pos = {1.0, 1.0};

  const double outer_radius = 5.0;
  const double inner_radius = 2.0;
  const chervov::point_t outer_pos = {8.0, 3.0};
  const chervov::point_t inner_pos = {9.0, 3.0};

  const double radius_x = 3.0;
  const double radius_y = 1.5;
  const chervov::point_t ellipse_pos = {-4.0, 2.0};

  chervov::Shape *shapes[array_size] = {};

  try
  {
    shapes[0] = new chervov::Rectangle(rect_width, rect_height, rect_pos);
    shapes[1] = new chervov::Rubber(inner_radius, inner_pos, outer_radius, outer_pos);
    shapes[2] = new chervov::Ellipse(radius_x, radius_y, ellipse_pos);

    std::cout << "Before scalling:" << "\n";
    printShapes(shapes, array_size);
    chervov::point_t point{0.0, 0.0};
    double factor = 0.0;
    std::cout << "Enter x, y and factor scale" << "\n";
    if (!(std::cin >> point.x >> point.y >> factor))
    {
      std::cerr << "Invalid input parameters" << "\n";
      deleteShapes(shapes, array_size);
      return 1;
    }
    chervov::scaleShapes(shapes, array_size, point, factor);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << "\n";
    chervov::deleteShapes(shapes, array_size);
    return 1;
  }

  std::cout << "After scalling:" << "\n";
  chervov::printShapes(shapes, array_size);

  deleteShapes(shapes, array_size);
  return 0;
}

void chervov::printShapes(chervov::Shape **shapes, size_t count)
{
  double total_area = 0.0;
  chervov::rectangle_t frame = shapes[0]->getFrameRect();
  double left = frame.pos.x - frame.width / 2;
  double right = frame.pos.x + frame.width / 2;
  double bottom = frame.pos.y - frame.height / 2;
  double top = frame.pos.y + frame.height / 2;

  for (size_t i = 0; i < count; ++i)
  {
    frame = shapes[i]->getFrameRect();
    const double area = shapes[i]->getArea();
    std::cout << "Shape " << i + 1 << "\n";
    std::cout << "Area: " << area << "\n";
    std::cout << "Frame: ";
    printFrame(frame);
    total_area += area;

    const double l = frame.pos.x - frame.width / 2;
    const double r = frame.pos.x + frame.width / 2;
    const double b = frame.pos.y - frame.height / 2;
    const double t = frame.pos.y + frame.height / 2;

    left = l < left ? l : left;
    right = r > right ? r : right;
    bottom = b < bottom ? b : bottom;
    top = t > top ? t : top;
  }

  std::cout << "Total area: " << total_area << "\n";
  std::cout << "Total frame: ";
  printFrame({right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}});
}

void chervov::printFrame(const chervov::rectangle_t &rect)
{
  std::cout << "width=" << rect.width << " height=" << rect.height << " pos=(" << rect.pos.x << ", " << rect.pos.y
            << ")\n";
}

void chervov::scaleShapes(chervov::Shape **shapes, size_t count, const point_t &point, double factor)
{
  for (size_t i = 0; i < count; ++i)
  {
    const chervov::rectangle_t frame_before = shapes[i]->getFrameRect();
    shapes[i]->move(point);
    const chervov::rectangle_t frame_after = shapes[i]->getFrameRect();

    const double center_x = frame_before.pos.x - (frame_after.pos.x - point.x);
    const double center_y = frame_before.pos.y - (frame_after.pos.y - point.y);

    shapes[i]->move(factor * (center_x - point.x), factor * (center_y - point.y));
    shapes[i]->scale(factor);
  }
}

void chervov::deleteShapes(chervov::Shape **shapes, size_t count)
{
  for (size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
}
