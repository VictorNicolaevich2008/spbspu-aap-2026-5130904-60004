#ifndef MIN_COUNTER_HPP
#define MIN_COUNTER_HPP

#include "ISeqProperty.hpp"

namespace yapparov
{
  class MinCounter: public ISeqProperty
  {
  private:
    int min_;
    int count_;

    int res() const override;
    void obr(int i) override;

  public:
    MinCounter();
  };
}

#endif
