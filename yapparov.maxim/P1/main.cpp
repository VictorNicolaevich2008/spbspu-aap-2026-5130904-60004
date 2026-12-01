#include <exception>
#include <iostream>
#include <stdexcept>
#include "MinCounter.hpp"

int main()
{
  try
  {
    yapparov::MinCounter c;
    yapparov::ISeqProperty& prop = c;
    int x = 0;
    while (std::cin >> x)
    {
      if (x == 0)
      {
        std::cout << prop() << '\n';
        return 0;
      }
      prop(x);
    }
    throw std::invalid_argument("invalid x");
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
