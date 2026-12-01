#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "shape.hpp"

namespace skiruta
{
  class Square: public Shape
  {
  public:
    Square(double side, point_t position);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    double side_;
    point_t position_;
  };
}
#endif
