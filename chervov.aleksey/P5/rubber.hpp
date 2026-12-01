#ifndef RUBBER_HPP
#define RUBBER_HPP
#include "shape.hpp"

namespace chervov
{
  class Rubber: public Shape
  {
  public:
    Rubber(double inner_radius, const point_t &inner_pos, double outer_radius, const point_t &outer_pos);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    double inner_radius_;
    double outer_radius_;
    point_t pos_;
    point_t offset_;
  };
}
#endif
