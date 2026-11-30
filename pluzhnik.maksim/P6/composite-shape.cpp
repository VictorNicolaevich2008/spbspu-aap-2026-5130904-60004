#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>
#include "../common/shape-utils.hpp"

pluzhnik::CompositeShape::CompositeShape() noexcept:
  size_(0),
  shapes_(nullptr)
{}

pluzhnik::CompositeShape::CompositeShape(const CompositeShape& other):
  size_(other.size_),
  shapes_(other.size_ > 0 ? new Shape*[other.size_]() : nullptr)
{
  std::size_t copied = 0;
  try
  {
    for (; copied < size_; ++copied)
    {
      shapes_[copied] = other.shapes_[copied]->clone();
    }
  }
  catch (...)
  {
    for (std::size_t i = 0; i < copied; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    throw;
  }
}

pluzhnik::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  size_(other.size_),
  shapes_(other.shapes_)
{
  other.size_ = 0;
  other.shapes_ = nullptr;
}

pluzhnik::CompositeShape::~CompositeShape()
{
  clear();
}

pluzhnik::CompositeShape& pluzhnik::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

pluzhnik::CompositeShape& pluzhnik::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

void pluzhnik::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void pluzhnik::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void pluzhnik::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::add");
  }

  Shape* const cloned = shape.clone();
  Shape** new_shapes = nullptr;
  try
  {
    new_shapes = new Shape*[size_ + 1];
  }
  catch (...)
  {
    delete cloned;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  new_shapes[index] = cloned;
  for (std::size_t i = index; i < size_; ++i)
  {
    new_shapes[i + 1] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

pluzhnik::Shape& pluzhnik::CompositeShape::first()
{
  return at(0);
}

const pluzhnik::Shape& pluzhnik::CompositeShape::first() const
{
  return at(0);
}

pluzhnik::Shape& pluzhnik::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

const pluzhnik::Shape& pluzhnik::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

pluzhnik::Shape& pluzhnik::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::at");
  }
  return *shapes_[index];
}

const pluzhnik::Shape& pluzhnik::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::at");
  }
  return *shapes_[index];
}

pluzhnik::Shape& pluzhnik::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const pluzhnik::Shape& pluzhnik::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void pluzhnik::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::remove");
  }

  if (size_ == 1)
  {
    clear();
    return;
  }

  Shape** const new_shapes = new Shape*[size_ - 1];
  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    new_shapes[i - 1] = shapes_[i];
  }

  delete shapes_[index];
  delete[] shapes_;
  shapes_ = new_shapes;
  --size_;
}

void pluzhnik::CompositeShape::dropFirst()
{
  remove(0);
}

void pluzhnik::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void pluzhnik::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t pluzhnik::CompositeShape::size() const noexcept
{
  return size_;
}

bool pluzhnik::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

double pluzhnik::CompositeShape::getArea() const
{
  return getTotalArea(shapes_, size_);
}

pluzhnik::rectangle_t pluzhnik::CompositeShape::getFrameRect() const
{
  return getTotalFrameRect(shapes_, size_);
}

void pluzhnik::CompositeShape::move(const point_t& pos)
{
  const rectangle_t frame = getFrameRect();
  move(pos.x - frame.pos.x, pos.y - frame.pos.y);
}

void pluzhnik::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void pluzhnik::CompositeShape::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i)
  {
    scaleFromPoint(*shapes_[i], center, factor);
  }
}

void pluzhnik::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(size_, other.size_);
  std::swap(shapes_, other.shapes_);
}
