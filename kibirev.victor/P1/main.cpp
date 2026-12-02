#include <iostream>
#include <stdexcept>
#include "pythtrip.hpp"

int main()
{
  using kibirev::Piftr;
  Piftr cnt;
  try
  {
    int value = 0;
    if (!(std::cin >> value))
    {
      throw std::invalid_argument("Not a number");
    }
    while (value != 0)
    {
      cnt(value);
      if (!(std::cin >> value))
      {
        throw std::invalid_argument("Not a number");
      }
    }
    if (cnt.getCounter() == 0)
    {
      std::cout << cnt();
    }
    else
    {
      throw std::logic_error("Not enough elements");
    }
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
  catch (const std::logic_error& e)
  {
    std::cerr << e.what() << '\n';
    return 2;
  }
}
