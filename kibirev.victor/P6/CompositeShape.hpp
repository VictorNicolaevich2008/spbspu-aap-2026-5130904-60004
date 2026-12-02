#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"
namespace kibirev
{
  class CompositeShape
  {
  private:
    Shape **array_ = nullptr;
    size_t len_ = 0;
  public:
    void append(const Shape &);
    void preappend(const Shape &);
    void add(size_t, const Shape &);
    Shape &last() const;
    Shape &first() const;
    Shape *&get(size_t pos);
    Shape *&at(size_t pos);
    void remove(size_t);
    void dropFirst();
    void dropLast();
    void clear();
    size_t size() const;
    bool empty() const;
    CompositeShape();
    CompositeShape(const CompositeShape &);
    CompositeShape &operator=(const CompositeShape &);
    CompositeShape(CompositeShape &&);
    CompositeShape &operator=(CompositeShape &&);
    ~CompositeShape();
  };
}
#endif
