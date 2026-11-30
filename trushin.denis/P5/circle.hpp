#ifndef CIRCLE_HPP
#define CIRCLE_HPP
#include "shape.hpp"
namespace trushin
{
  class Circle: public Shape
  {
  private:
    double radius_;
    point_t center_;

  public:
    Circle(double radius, point_t center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  };
}
#endif
