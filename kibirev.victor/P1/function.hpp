#ifndef FUNCTION_HPP
#define FUNCTION_HPP
#include <cstddef>

namespace kibirev
{
  struct ISeqProperty
  {
    virtual ~ISeqProperty() = default;
  private:
    virtual size_t operator()() const = 0;
    virtual void operator()(long long value) = 0;
  };
}

#endif
