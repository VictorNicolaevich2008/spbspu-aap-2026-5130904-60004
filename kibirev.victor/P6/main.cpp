#include "../common/Rectangle.hpp"
#include "../common/Ring.hpp"
#include "../common/Rubber.hpp"
#include "../common/shape.hpp"
#include "CompositeShape.hpp"
#include "functions.hpp"
#include <algorithm>
#include <iostream>
using namespace kibirev;
int main()
{
  const double rw = 4.0;
  const double rh = 2.0;
  const point_t rc = {3.0, 2.0};
  const double rin = 3.0;
  const double rout = 1.0;
  const point_t ric = {-4.0, 2.0};
  const double ur1 = 1.0;
  const double ur2 = 4.0;
  const point_t uc1 = {2.0, -3.0};
  const point_t uc2 = {5.0, -3.0};
  CompositeShape compsh;
  try
  {
    compsh.append(Rectangle(rw, rh, rc));
    compsh.add(1, Ring(rin, rout, ric));
    compsh.preappend(Rubber(ur1, ur2, uc1, uc2));
    getInfo(compsh);
    point_t pp = {0.0, 0.0};
    std::cout << "Enter point for Isotrop_scale by point.\n";
    if (!(std::cin >> pp))
    {
      throw std::invalid_argument("Not numbers\n");
    }
    double k = 0.0;
    std::cout << "Enter k for scale.\n";
    if (!(std::cin >> k))
    {
      throw std::invalid_argument("Not a number.\n");
    }
    isotropPoint(compsh, pp, k);
    getInfo(compsh);
    return 0;
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
  catch (const std::out_of_range &e)
  {
    std::cerr << e.what() << '\n';
    return 2;
  }
  catch (const std::logic_error &e)
  {
    std::cerr << e.what() << '\n';
    return 3;
  }
}
