#include "iseq_property.hpp"

void pluzhnik::ISeqProperty::operator()(int val)
{
  next(val);
}

std::size_t pluzhnik::ISeqProperty::operator()() const
{
  return result();
}
