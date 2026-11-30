#include "max_counter_len.hpp"
#include <limits>
#include <stdexcept>

pluzhnik::MaxCounterLen::MaxCounterLen():
  max_len_pos_(0),
  len_pos_(0),
  temp_val_(0),
  is_first_(true)
{}

void pluzhnik::MaxCounterLen::next(int val)
{
  if (val == 0)
  {
    if (len_pos_ > max_len_pos_)
    {
      max_len_pos_ = len_pos_;
    }
    return;
  }

  if (is_first_)
  {
    len_pos_ = 1;
    is_first_ = false;
  }
  else if (val >= temp_val_)
  {
    if (len_pos_ < std::numeric_limits< std::size_t >::max())
    {
      ++len_pos_;
    }
    else
    {
      throw std::overflow_error("Error: overflow len_pos");
    }
  }
  else
  {
    if (len_pos_ > max_len_pos_)
    {
      max_len_pos_ = len_pos_;
    }
    len_pos_ = 1;
  }

  temp_val_ = val;
}

std::size_t pluzhnik::MaxCounterLen::result() const
{
  return max_len_pos_;
}
