#include "ISeqProperty.hpp"

namespace yapparov
{
  int ISeqProperty::operator()() const
  {
    return res();
  }
  void ISeqProperty::operator()(int i)
  {
    obr(i);
  }
}
