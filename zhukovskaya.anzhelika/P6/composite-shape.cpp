#include "composite-shape.hpp"
#include <new>
#include <cstddef>
#include <stdexcept>
#include <iostream>
namespace zhukovskaya
{
  void CompositeShape::clear()
  {
    for (size_t i = 0; i < cnt; ++i)
    {
      delete shapes[i];
    }
    delete[] shapes;
    shapes = nullptr;
    cnt = 0;
  }
  CompositeShape::CompositeShape():
  shapes(nullptr),
  cnt(0)
  {}

  CompositeShape::~CompositeShape()
  {
    for (size_t i = 0; i < cnt; ++i)
    {
      delete shapes[i];
    }
    delete[] shapes;
  }
  CompositeShape::CompositeShape(const CompositeShape &other):
  shapes(other.cnt == 0 ? nullptr : new Shape*[other.cnt]),
  cnt(0)
  {
    try
    {
      for (size_t i = 0; i < cnt; ++i)
      {
        shapes[i] = other.shapes[i]->copy();
        cnt++;
      }
    }
    catch(...)
    {
      CompositeShape::~CompositeShape();
      return;
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  shapes(other.shapes),
  cnt(other.cnt)
  {
    other.shapes = nullptr;
    other.cnt = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this == &other)
    {
      return *this;
    }
    CompositeShape temp(other);
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this == &other) {
      return *this;
    }
    for (size_t i = 0; i < cnt; ++i)
    {
      clear();
    }
    shapes = other.shapes;
    cnt = other.cnt;

    other.shapes = nullptr;
    other.cnt = 0;
    return *this;
  }

  void CompositeShape::append(Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("the shape is nullptr");
    }
    Shape** new_arr = new Shape*[cnt + 1];
    for (size_t i = 0; i < cnt; ++i)
    {
      new_arr[i] = shapes[i];
    }
    new_arr[cnt] = shape;
    cnt++;

    delete[] shapes;
    shapes = new_arr;
  }

  void CompositeShape::preappend(Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("the shape is nullptr");
    }
    Shape** new_arr = new Shape*[cnt + 1];
    for (size_t i = 0; i < cnt; ++i)
    {
      new_arr[i + 1] = shapes[i];
    }
    new_arr[0] = shape;
    cnt++;
    delete[] shapes;
    shapes = new_arr;
  }

  void CompositeShape::add(size_t ind, Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("the shape is nullptr");
    }
    if (ind >= cnt)
    {
      throw std::out_of_range("the index is out of range of array, must be < cnt");
    }
    Shape** new_arr = new Shape*[cnt + 1];
    for (size_t i = 0; i < ind; ++i)
    {
      new_arr[i] = shapes[i];
    }
    new_arr[ind] = shape;
    for (size_t i = ind + 1; i < cnt; ++i)
    {
      new_arr[i + 1] = shapes[i];
    }
    delete[] shapes;
    cnt++;
    shapes = new_arr;
  }

  void CompositeShape::remove(size_t ind)
  {
    if (ind > cnt)
    {
      throw std::out_of_range("the index is out of range of array, must be < cnt");
    }
    delete shapes[ind];
    if (cnt == 1)
    {
      delete[] shapes;
      cnt = 0;
      shapes = nullptr;
      return;
    }

    Shape** new_arr = new Shape*[cnt - 1];
    for (size_t i = 0; i < ind; ++i)
    {
      new_arr[i] = shapes[i];
    }
    for (size_t i = ind + 1; i < cnt; ++i)
    {
      new_arr[i - 1] = shapes[i];
    }
    delete[] shapes;
    shapes = new_arr;
    cnt--;
  }

  void CompositeShape::dropFirst()
  {
    if (cnt == 0)
    {
      throw std::out_of_range("the array is already empty");
    }
    if (cnt == 1)
    {
      delete[] shapes;
      cnt = 0;
      shapes = nullptr;
      return;
    }
    delete shapes[0];

    Shape** new_arr = new Shape*[cnt - 1];
    for (size_t i = 0; i < cnt - 1; ++i)
    {
      new_arr[i] = shapes[i + 1];
    }
    delete[] shapes;
    shapes = new_arr;
    cnt--;
  }

  void CompositeShape::dropLast()
  {
    if (cnt == 0)
    {
      throw std::out_of_range("the array is already empty");
    }
    if (cnt == 1)
    {
      delete[] shapes;
      cnt = 0;
      shapes = nullptr;
      return;
    }
    Shape** new_arr = new Shape*[cnt - 1];
    for (size_t i = 0; i < cnt - 1; ++i)
    {
      new_arr[i] = shapes[i];
    }
    delete[] shapes;
    shapes = new_arr;
    cnt--;
  }

  Shape& CompositeShape::last()
  {
    return *shapes[cnt - 1];
  }

  const Shape& CompositeShape::last() const
  {
    return *shapes[cnt - 1];
  }

  Shape& CompositeShape::first()
  {
    return *shapes[0];
  }

  const Shape& CompositeShape::first() const
  {
    return *shapes[0];
  }

  Shape& CompositeShape::get(size_t ind)
  {
    if (ind >= cnt)
    {
      throw std::out_of_range("the index is out of range if array? must be < cnt");
    }
    return *shapes[ind];
  }

  const Shape& CompositeShape::get(size_t ind) const
  {
    if (ind >= cnt)
    {
      throw std::out_of_range("the index is out of range if array? must be < cnt");
    }
    return *shapes[ind];
  }

  Shape& CompositeShape::at(size_t ind)
  {
    return *shapes[ind];
  }

  const Shape& CompositeShape::at(size_t ind) const
  {
    return *shapes[ind];
  }

  size_t CompositeShape::size() const noexcept
  {
    return cnt;
  }

  bool CompositeShape::empty() const noexcept
  {
    return cnt == 0;
  }
}
