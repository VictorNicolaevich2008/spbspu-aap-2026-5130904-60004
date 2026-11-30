#ifndef MAX_COUNTER_LEN_HPP
#define MAX_COUNTER_LEN_HPP

#include <cstddef>
#include "iseq_property.hpp"

namespace pluzhnik
{
  struct MaxCounterLen: public ISeqProperty
  {
    MaxCounterLen();

  private:
    void next(int val) override;
    std::size_t result() const override;

    std::size_t max_len_pos_;
    std::size_t len_pos_;
    int temp_val_;
    bool is_first_;
  };
}

#endif
