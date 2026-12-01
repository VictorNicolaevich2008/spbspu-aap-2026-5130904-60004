#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "rectangle.hpp"
#include "shape.hpp"
#include "square.hpp"
#include "xsquare.hpp"

namespace skiruta
{
  constexpr double HALF_DIVISOR = 2.0;
  constexpr size_t FIRST_INDEX = 1;
  constexpr double RECTANGLE_WIDTH = 4.0;
  constexpr double RECTANGLE_HEIGHT = 6.0;
  constexpr double SQUARE_SIDE = 3.0;
  constexpr double SQUARE_CENTER_X = 2.0;
  constexpr double SQUARE_CENTER_Y = 1.0;
  constexpr double X_SQUARE_SIDE = 2.0;
  constexpr double X_SQUARE_CENTER_X = -2.0;
  constexpr double X_SQUARE_CENTER_Y = -1.0;

  double getTotalArea(const Shape *const *const shapes, std::size_t count)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      total += shapes[i]->getArea();
    }
    return total;
  }

  rectangle_t getTotalFrameRect(const Shape *const *const shapes, std::size_t count)
  {
    if (count == 0)
    {
      return rectangle_t{0.0, 0.0, point_t{0.0, 0.0}};
    }

    const rectangle_t firstFrame = shapes[0]->getFrameRect();
    double min_x = firstFrame.pos.x - firstFrame.width / HALF_DIVISOR;
    double max_x = firstFrame.pos.x + firstFrame.width / HALF_DIVISOR;
    double min_y = firstFrame.pos.y - firstFrame.height / HALF_DIVISOR;
    double max_y = firstFrame.pos.y + firstFrame.height / HALF_DIVISOR;

    for (std::size_t i = FIRST_INDEX; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width / HALF_DIVISOR);
      max_x = std::max(max_x, frame.pos.x + frame.width / HALF_DIVISOR);
      min_y = std::min(min_y, frame.pos.y - frame.height / HALF_DIVISOR);
      max_y = std::max(max_y, frame.pos.y + frame.height / HALF_DIVISOR);
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    return rectangle_t{width, height, point_t{min_x + width / HALF_DIVISOR, min_y + height / HALF_DIVISOR}};
  }

  void scaleAboutPoint(Shape &shape, const point_t &center, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("factor must be positive");
    }

    const rectangle_t frame = shape.getFrameRect();
    const double dx = frame.pos.x - center.x;
    const double dy = frame.pos.y - center.y;

    shape.move(center);
    shape.scale(factor);
    shape.move(dx * factor, dy * factor);
  }

  void scaleAll(Shape *const *const shapes, std::size_t count, const point_t &center, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleAboutPoint(*shapes[i], center, factor);
    }
  }

  void printState(const Shape *const *const shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      std::cout << "  figure " << i + FIRST_INDEX << ": area = " << shapes[i]->getArea()
                << ", frame: width = " << frame.width << ", height = " << frame.height << ", center = (" << frame.pos.x
                << ", " << frame.pos.y << ")\n";
    }

    std::cout << "  total area = " << getTotalArea(shapes, count) << "\n";
    const rectangle_t total = getTotalFrameRect(shapes, count);
    std::cout << "  total frame: width = " << total.width << ", height = " << total.height << ", center = ("
              << total.pos.x << ", " << total.pos.y << ")\n";
  }
}

int main()
{
  skiruta::Rectangle rectangle(skiruta::RECTANGLE_WIDTH, skiruta::RECTANGLE_HEIGHT, skiruta::point_t{0.0, 0.0});
  skiruta::Square square(skiruta::SQUARE_SIDE, skiruta::point_t{skiruta::SQUARE_CENTER_X, skiruta::SQUARE_CENTER_Y});
  skiruta::XSquare x_square(
      skiruta::X_SQUARE_SIDE, skiruta::point_t{skiruta::X_SQUARE_CENTER_X, skiruta::X_SQUARE_CENTER_Y});

  skiruta::Shape *const shapes[] = {&rectangle, &square, &x_square};
  const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

  std::cout << "Before scaling: \n";
  skiruta::printState(shapes, count);

  try
  {
    skiruta::point_t center{};
    double factor = 0.0;
    std::cout << "Enter point coordinates and factor of scaling: ";
    if (!(std::cin >> center.x >> center.y >> factor))
    {
      throw std::invalid_argument("wrong input");
    }
    if (factor <= 0.0)
    {
      throw std::invalid_argument("factor must be positive");
    }
    skiruta::scaleAll(shapes, count, center, factor);
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  std::cout << "After scaling: \n";
  skiruta::printState(shapes, count);
  return 0;
}
