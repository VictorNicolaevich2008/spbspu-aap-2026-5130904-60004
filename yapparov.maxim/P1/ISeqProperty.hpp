#ifndef ISEQ_PROPERTY_HPP
#define ISEQ_PROPERTY_HPP

namespace yapparov
{
  class ISeqProperty
  {
  private:
    virtual int res() const = 0;
    virtual void obr(int i) = 0;
  public:
    int operator()() const;
    void operator()(int i);
    virtual ~ISeqProperty() = default;
  };
}

#endif
