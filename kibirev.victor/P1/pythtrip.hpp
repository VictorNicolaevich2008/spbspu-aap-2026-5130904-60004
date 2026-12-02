#ifndef PYTHTRIP_HPP
#define PYTHTRIP_HPP
#include "function.hpp"

namespace kibirev
{
  struct Piftr: public ISeqProperty
  {
    Piftr() = default;
    size_t operator()() const override;
    void operator()(long long value) override;
    size_t getCounter() const;
  private:
    long long sum_ = 0;
    size_t count_ = 0;
    size_t position_ = 0;
    bool valid_ = true;
  };
}
#endif
