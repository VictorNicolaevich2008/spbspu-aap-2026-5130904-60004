#include <cstdio>
#include <iostream>
#include <new>
#include "array_read.hpp"
#include "minimums.hpp"

int main(int argc, char *argv[])
{
  if (argc != 4)
  {
    std::cerr << "Error: Wrong number of arguments" << std::endl;
    return 1;
  }

  int mode = 0;
  char extra = '\0';
  if (std::sscanf(argv[1], "%d%c", &mode, &extra) != 1 || (mode != 1 && mode != 2))
  {
    std::cerr << "Error: mode" << std::endl;
    return 2;
  }

  if (std::freopen(argv[2], "r", stdin) == nullptr)
  {
    std::cerr << "Error: input file" << std::endl;
    return 2;
  }

  if (std::freopen(argv[3], "w", stdout) == nullptr)
  {
    std::cerr << "Error: output file" << std::endl;
    return 2;
  }

  int rows = 0;
  int cols = 0;
  if (!(std::cin >> rows >> cols) || rows < 0 || cols < 0)
  {
    std::cerr << "Error: size" << std::endl;
    return 2;
  }

  const int total_elements = rows * cols;
  int result = 0;

  if (mode == 1)
  {
    const int max_static_size = 10000;
    if (total_elements > max_static_size)
    {
      std::cerr << "Error: limit rows * cols" << std::endl;
      return 2;
    }
    int static_buffer[max_static_size];

    if (!pluzhnik::readMatrix(std::cin, static_buffer, total_elements))
    {
      std::cerr << "Error: input data" << std::endl;
      return 2;
    }

    result = pluzhnik::countLocalMinima(static_buffer, rows, cols);
  }
  else
  {
    int *const dynamic_buffer = new (std::nothrow) int[total_elements];
    if (dynamic_buffer == nullptr)
    {
      std::cerr << "Error: memory" << std::endl;
      return 2;
    }

    if (!pluzhnik::readMatrix(std::cin, dynamic_buffer, total_elements))
    {
      std::cerr << "Error: data" << std::endl;
      delete[] dynamic_buffer;
      return 2;
    }

    result = pluzhnik::countLocalMinima(dynamic_buffer, rows, cols);
    delete[] dynamic_buffer;
  }

  std::cout << result << std::endl;

  return 0;
}
