#include "pythtrip.hpp"

namespace kibirev
{
  void Piftr::operator()(long long value)
  {
    if (position_ == 0)
    {
      sum_ = 0;
      valid_ = value > 0;
      if (valid_)
      {
        sum_ = value * value;
      }
      ++position_;
      return;
    }

    if (position_ == 1)
    {
      if (value <= 0)
      {
        valid_ = false;
      }
      else if (valid_)
      {
        sum_ += value * value;
      }
      ++position_;
      return;
    }

    if (valid_ && value > 0 && sum_ == value * value)
    {
      ++count_;
    }
    position_ = 0;
    sum_ = 0;
    valid_ = true;
  }

  size_t Piftr::operator()() const
  {
    return count_;
  }

  size_t Piftr::getCounter() const
  {
    return position_;
  }
}
