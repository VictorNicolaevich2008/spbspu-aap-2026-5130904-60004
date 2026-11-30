#include <algorithm>
#include <iostream>
#include <stdexcept>
#include "base-types.hpp"
#include "complexquad.hpp"
#include "polygon.hpp"
#include "rectangle.hpp"
#include "shape.hpp"

namespace yapparov
{
  const double two = 2.0;
  const double rect_width = 4.0;
  const double rect_height = 2.0;
  const int shape_count = 3;
  const int poly_count = 5;
  void scaleShapes(Shape** shapes, const point_t& p, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("invalid k");
    }
    for (int i = 0; i < shape_count; i++)
    {
      const point_t old = shapes[i]->getFrameRect().pos;
      shapes[i]->move(p);
      const point_t now = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(k);
      shapes[i]->move((old.x - now.x) * k, (old.y - now.y) * k);
    }
  }
  rectangle_t totalFrame(Shape** shapes)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width / two;
    double max_x = first.pos.x + first.width / two;
    double min_y = first.pos.y - first.height / two;
    double max_y = first.pos.y + first.height / two;
    for (int i = 1; i < shape_count; i++)
    {
      const rectangle_t r = shapes[i]->getFrameRect();
      min_x = std::min(min_x, r.pos.x - r.width / two);
      max_x = std::max(max_x, r.pos.x + r.width / two);
      min_y = std::min(min_y, r.pos.y - r.height / two);
      max_y = std::max(max_y, r.pos.y + r.height / two);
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
  void printFrame(const rectangle_t& r)
  {
    std::cout << "width = " << r.width << ", height = " << r.height << ", center = (" << r.pos.x << ", " << r.pos.y
              << ")\n";
  }
  void showInfo(Shape** shapes, const char** names)
  {
    double total_area = 0.0;
    for (int i = 0; i < shape_count; i++)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << names[i] << ": area = " << area << ", ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Total frame: ";
    printFrame(totalFrame(shapes));
  }
}

int main()
{
  using namespace yapparov;
  const point_t rect_pos = {0, 0};
  const point_t quad_a = {1, 1};
  const point_t quad_b = {5, 5};
  const point_t quad_c = {5, 1};
  const point_t quad_d = {1, 5};
  const point_t poly[poly_count] = {{0, 0}, {4, 0}, {4, 3}, {2, 5}, {0, 3}};
  try
  {
    Rectangle rect(rect_width, rect_height, rect_pos);
    Complexquad quad(quad_a, quad_b, quad_c, quad_d);
    Polygon polygon(poly, poly_count);
    Shape* shapes[shape_count] = {&rect, &quad, &polygon};
    const char* names[shape_count] = {"Rectangle", "Complexquad", "Polygon"};
    std::cout << "Before:\n";
    showInfo(shapes, names);
    point_t p;
    double k = 0.0;
    if (!(std::cin >> p.x >> p.y >> k))
    {
      throw std::invalid_argument("invalid input");
    }
    scaleShapes(shapes, p, k);
    std::cout << "\nAfter:\n";
    showInfo(shapes, names);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
