#include "String.hpp"
#include <iostream>
#include <stdexcept>
int main()
{
  try
  {
    std::cout << "Enter string:\n";
    const kibirev::String st("hello");
    kibirev::String b;
    if (!(std::cin >> b))
    {
      throw std::invalid_argument("No input\n");
    }
    std::cout << (st == b);
  }
  catch (const std::out_of_range &e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << e.what() << '\n';
    return 2;
  }
}
