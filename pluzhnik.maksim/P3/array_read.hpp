#ifndef ARRAY_READ_HPP
#define ARRAY_READ_HPP

#include <istream>

namespace pluzhnik
{
  bool readMatrix(std::istream &in, int *matrix, int total_elements);
}

#endif
