#include "MinCounter.hpp"

namespace yapparov
{
  MinCounter::MinCounter():
    min_(0),
    count_(0)
  {}
  void MinCounter::obr(int i)
  {
    if (count_ == 0 || i < min_)
    {
      min_ = i;
      count_ = 1;
    }
    else if (i == min_)
    {
      ++count_;
    }
  }
  int MinCounter::res() const
  {
    return count_;
  }
}
