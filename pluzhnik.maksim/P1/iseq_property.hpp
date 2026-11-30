#ifndef ISEQ_PROPERTY_HPP
#define ISEQ_PROPERTY_HPP

#include <cstddef>

namespace pluzhnik
{
  struct ISeqProperty
  {
    virtual ~ISeqProperty() = default;
    void operator()(int val);
    std::size_t operator()() const;

  private:
    virtual void next(int val) = 0;
    virtual std::size_t result() const = 0;
  };
}

#endif
