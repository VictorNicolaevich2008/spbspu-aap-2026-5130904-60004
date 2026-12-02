#ifndef FUNCTIONS_HPP
#define FUNCTIONS_HPP
#include "CompositeShape.hpp"
namespace kibirev
{
  rectangle_t getTotalFrame(CompositeShape &shape);
  void isotropPoint(CompositeShape &shape, point_t p, double k);
  void sumArea(CompositeShape &shape);
  void getInfo(CompositeShape &shape);
}
#endif
