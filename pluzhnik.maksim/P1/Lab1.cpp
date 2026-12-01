#include <iostream>
#include <stdexcept>
#include "iseq_property.hpp"
#include "max_counter_len.hpp"

int main()
{
  pluzhnik::ISeqProperty* prop = nullptr;
  try
  {
    prop = new pluzhnik::MaxCounterLen();
    int val = 0;

    while (true)
    {
      if (!(std::cin >> val))
      {
        throw std::invalid_argument("Error: invalid input format");
      }

      (*prop)(val);

      if (val == 0)
      {
        break;
      }
    }

    std::cout << (*prop)() << "\n";
    delete prop;
    return 0;
  }
  catch (const std::exception& e)
  {
    delete prop;
    std::cerr << e.what() << "\n";
    return 1;
  }
}
