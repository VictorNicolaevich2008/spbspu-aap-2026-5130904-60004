#ifndef FUNCTIONS_HPP
#define FUNCTIONS_HPP
#include "../common/shape.hpp"
#include "CompositeShape.hpp"
namespace kibirev
{
  rectangle_t getTotalFrame(CompositeShape& shape);
  void isotrop_point(CompositeShape& shape, point_t p, double k);
  void sum_Area(CompositeShape& shape);
  void get_Info(CompositeShape& shape);
}
#endif
