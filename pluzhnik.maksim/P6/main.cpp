#include <iostream>
#include <iomanip>
#include <stdexcept>
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape-utils.hpp"
#include "composite-shape.hpp"

namespace pluzhnik
{
  void printCompositeInfo(std::ostream& out, const CompositeShape& composite)
  {
    out << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      const rectangle_t frame = composite.get(i).getFrameRect();
      out << "Shape #" << (i + 1) << ": area = " << composite.get(i).getArea() << ", frame = [w: " << frame.width
          << ", h: " << frame.height << ", pos: (" << frame.pos.x << ", " << frame.pos.y << ")]\n";
    }
    const rectangle_t total_frame = composite.getFrameRect();
    out << "Total area = " << composite.getArea() << "\n"
        << "Total frame = [w: " << total_frame.width << ", h: " << total_frame.height << ", pos: (" << total_frame.pos.x
        << ", " << total_frame.pos.y << ")]\n";
  }

  void scaleCompositeFromPoint(CompositeShape& composite, const point_t& center, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    const rectangle_t frame = composite.getFrameRect();
    const double dx = frame.pos.x - center.x;
    const double dy = frame.pos.y - center.y;

    composite.move(center);
    composite.scale(factor);
    composite.move(dx * factor, dy * factor);
  }
}

int main()
{
  const double rect1_w = 4.0;
  const double rect1_h = 2.0;
  const pluzhnik::point_t rect1_pos{1.0, 3.0};

  const pluzhnik::rectangle_t rect2_data{6.0, 4.0, {-2.0, -1.0}};

  const double ellipse_rx = 3.0;
  const double ellipse_ry = 2.0;
  const pluzhnik::point_t ellipse_pos{0.0, 4.0};

  const double ring_outer_r = 5.0;
  const double ring_inner_r = 2.0;
  const pluzhnik::point_t ring_pos{-3.0, 2.0};

  try
  {
    const pluzhnik::Rectangle rect1(rect1_w, rect1_h, rect1_pos);
    const pluzhnik::Rectangle rect2(rect2_data);
    const pluzhnik::Ellipse ellipse(ellipse_rx, ellipse_ry, ellipse_pos);
    const pluzhnik::Ring ring(ring_outer_r, ring_inner_r, ring_pos);

    pluzhnik::CompositeShape composite;
    composite.append(rect1);
    composite.preappend(rect2);
    composite.append(ellipse);
    composite.append(ring);

    std::cout << "--- Before scale ---\n";
    pluzhnik::printCompositeInfo(std::cout, composite);

    double cx = 0.0;
    double cy = 0.0;
    double factor = 0.0;

    if (!(std::cin >> cx >> cy >> factor))
    {
      throw std::invalid_argument("Error: invalid scale input");
    }
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Error: scale factor must be positive");
    }

    const pluzhnik::point_t scale_center{cx, cy};
    pluzhnik::scaleCompositeFromPoint(composite, scale_center, factor);

    std::cout << "--- After scale ---\n";
    pluzhnik::printCompositeInfo(std::cout, composite);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }

  return 0;
}
