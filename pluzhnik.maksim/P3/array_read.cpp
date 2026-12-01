#include "array_read.hpp"

namespace pluzhnik
{
  bool readMatrix(std::istream &in, int *matrix, int total_elements)
  {
    for (int i = 0; i < total_elements; ++i)
    {
      if (!(in >> matrix[i]))
      {
        return false;
      }
    }
    return true;
  }
}
