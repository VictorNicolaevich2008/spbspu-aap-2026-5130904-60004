#ifndef BUBBLE_HPP
#define BUBBLE_HPP
#include "shape.hpp"
namespace trushin
{
  class Bubble: public Shape
  {
  private:
    double radius_;
    point_t necenter_;
    point_t center_;

  public:
    Bubble(double radius, point_t necenter, point_t center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  };
}
#endif

