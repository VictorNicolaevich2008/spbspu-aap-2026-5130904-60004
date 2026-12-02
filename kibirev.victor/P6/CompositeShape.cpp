#include "CompositeShape.hpp"
#include "../common/shape.hpp"
#include <stdexcept>
using namespace kibirev;

CompositeShape::CompositeShape()
{
  array_ = new Shape *[0];
  len_ = 0;
}

CompositeShape::CompositeShape(const CompositeShape &other)
{
  len_ = other.len_;
  array_ = new Shape *[len_];
  for (size_t i = 0; i < len_; i++)
  {
    array_[i] = other.array_[i]->clone();
  }
}

CompositeShape &CompositeShape::operator=(const CompositeShape &other)
{
  const size_t tmplen = other.len_;
  Shape **const arrtmp = new Shape *[tmplen];
  for (size_t i = 0; i < other.len_; i++)
  {
    arrtmp[i] = other.array_[i]->clone();
  }
  for (size_t i = 0; i < len_; i++)
  {
    delete array_[i];
  }
  delete[] array_;
  array_ = arrtmp;
  len_ = tmplen;
  return *this;
}

CompositeShape::CompositeShape(CompositeShape &&other)
{
  std::swap(len_, other.len_);
  std::swap(array_, other.array_);
}

CompositeShape &CompositeShape::operator=(CompositeShape &&other)
{
  if (&other == this)
  {
    return *this;
  }
  for (size_t i = 0; i < len_; i++)
  {
    delete array_[i];
  }
  delete[] array_;
  array_ = other.array_;
  len_ = other.len_;
  other.array_ = nullptr;
  other.len_ = 0;
  return *this;
}

void CompositeShape::append(const Shape &other)
{
  Shape *const copy = other.clone();
  Shape **const arrtmp = new Shape *[len_ + 1];
  for (size_t i = 0; i < len_; i++)
  {
    arrtmp[i] = array_[i];
  }
  arrtmp[len_] = copy;
  delete[] array_;
  array_ = arrtmp;
  len_ = len_ + 1;
}

void CompositeShape::preappend(const Shape &other)
{
  Shape *const copy = other.clone();
  Shape **const arrtmp = new Shape *[len_ + 1];
  for (size_t i = 0; i < len_; i++)
  {
    arrtmp[i + 1] = array_[i];
  }
  arrtmp[0] = copy;
  delete[] array_;
  array_ = arrtmp;
  len_ = len_ + 1;
}

void CompositeShape::add(size_t pos, const Shape &other)
{
  if (pos > len_)
  {
    throw std::out_of_range("Out of range for add\n");
  }
  Shape *const copy = other.clone();
  Shape **const arrtmp = new Shape *[len_ + 1];
  for (size_t i = 0; i < pos; i++)
  {
    arrtmp[i] = array_[i];
  }
  arrtmp[pos] = copy;
  for (size_t i = pos; i < len_; i++)
  {
    arrtmp[i + 1] = array_[i];
  }
  delete[] array_;
  array_ = arrtmp;
  len_ = len_ + 1;
}
Shape &CompositeShape::last() const
{
  if (len_ == 0)
  {
    throw std::logic_error("Array is empty\n");
  }
  return *array_[len_ - 1];
}
Shape &CompositeShape::first() const
{
  if (len_ == 0)
  {
    throw std::logic_error("Array is empty\n");
  }
  return *array_[0];
}
Shape *&CompositeShape::get(size_t pos)
{
  return array_[pos];
}

Shape *&CompositeShape::at(size_t pos)
{
  if (pos >= len_)
  {
    throw std::out_of_range("Index is out of range\n");
  }
  return array_[pos];
}

void CompositeShape::remove(size_t pos)
{
  if (pos >= len_)
  {
    throw std::out_of_range("Out of range for remove\n");
  }
  Shape **const arrtmp = new Shape *[len_ - 1];
  for (size_t i = 0; i < pos; i++)
  {
    arrtmp[i] = array_[i];
  }
  delete array_[pos];
  for (size_t i = pos + 1; i < len_; i++)
  {
    arrtmp[i - 1] = array_[i];
  }
  delete[] array_;
  array_ = arrtmp;
  --len_;
}
void CompositeShape::dropFirst()
{
  if (len_ == 0)
  {
    throw std::logic_error("Array is empty\n");
  }
  remove(0);
}
void CompositeShape::dropLast()
{
  if (len_ == 0)
  {
    throw std::logic_error("Array is empty\n");
  }
  remove(len_ - 1);
}
void CompositeShape::clear()
{
  for (size_t i = 0; i < len_; i++)
  {
    delete array_[i];
  }
  delete[] array_;
  array_ = nullptr;
  len_ = 0;
}
size_t CompositeShape::size() const
{
  return len_;
}
bool CompositeShape::empty() const
{
  return size() == 0;
}
CompositeShape::~CompositeShape()
{
  for (size_t i = 0; i < len_; i++)
  {
    delete array_[i];
  }
  delete[] array_;
}
