#include "minimums.hpp"

namespace pluzhnik
{
  int countLocalMinima(const int *matrix, int rows, int cols)
  {
    int count = 0;
    for (int i = 1; i < rows - 1; ++i)
    {
      for (int j = 1; j < cols - 1; ++j)
      {
        const int number = matrix[i * cols + j];

        const int top = matrix[(i - 1) * cols + j];
        const int under = matrix[(i + 1) * cols + j];
        const int left = matrix[i * cols + (j - 1)];
        const int right = matrix[i * cols + (j + 1)];

        if (number < top && number < under && number < left && number < right)
        {
          count++;
        }
      }
    }

    return count;
  }
}
