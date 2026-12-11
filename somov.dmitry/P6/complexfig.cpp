#include "complexfig.hpp"
#include <stdexcept>

namespace somov
{
  void Figure::checkPosition(size_t pos) const
  {
    if (pos >= k || k == 0)
    {
      throw std::out_of_range("ERROR: Position out of range!");
    }
  }

  Figure::Figure()
  {
    k = 0;
    shapes = nullptr;
  }

  Figure::Figure(const Figure& other):
    shapes(nullptr),
    k(0)
  {
    if (other.k == 0)
    {
      return;
    }
    shapes = new Shape*[other.k];
    try
    {
      for (; k < other.k; ++k)
      {
        shapes[k] = other.shapes[k]->clone();
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  Figure& Figure::operator=(const Figure& other)
  {
    if (this == &other)
    {
      return *this;
    }
    Figure new_fig(other);

    Shape** const temp = shapes;
    shapes = new_fig.shapes;
    new_fig.shapes = temp;

    const size_t temp_size = k;
    k = new_fig.k;
    new_fig.k = temp_size;

    return *this;
  }
  Figure::Figure(Figure&& other) noexcept:
    shapes(other.shapes),
    k(other.k)
  {
    other.shapes = nullptr;
    other.k = 0;
  }

  Figure& Figure::operator=(Figure&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      std::swap(shapes, other.shapes);
      std::swap(k, other.k);
    }
    return *this;
  }

  Figure::~Figure()
  {
    clear();
  }

  void Figure::preappend(const Shape& other)
  {
    add(other, 0);
  }

  void Figure::append(const Shape& other)
  {
    add(other, k);
  }

  void Figure::add(const Shape& other, size_t pos)
  {
    if (pos > k)
    {
      throw std::invalid_argument("ERROR: position must be >0 and <=k!");
    }

    Shape* const copy = other.clone();

    Shape** new_shapes = nullptr;
    try
    {
      new_shapes = new Shape*[k + 1];
    }
    catch (...)
    {
      delete copy;
      throw;
    }

    for (size_t i = 0; i < pos; ++i)
    {
      new_shapes[i] = shapes[i];
    }
    new_shapes[pos] = copy;
    for (size_t i = pos; i < k; ++i)
    {
      new_shapes[i + 1] = shapes[i];
    }

    delete[] shapes;
    shapes = new_shapes;
    k++;
  }

  const Shape& Figure::last() const
  {
    return at(k - 1);
  }

  Shape& Figure::last()
  {
    return at(k - 1);
  }

  const Shape& Figure::first() const
  {
    return at(0);
  }

  Shape& Figure::first()
  {
    return at(0);
  }
  Shape& Figure::at(size_t pos)
  {
    checkPosition(pos);
    return *shapes[pos];
  }

  const Shape& Figure::at(size_t pos) const
  {
    checkPosition(pos);
    return *shapes[pos];
  }

  Shape& Figure::get(size_t pos)
  {
    return *shapes[pos];
  }

  const Shape& Figure::get(size_t pos) const
  {
    return *shapes[pos];
  }

  void Figure::remove(size_t pos)
  {
    checkPosition(pos);

    Shape** new_shapes = nullptr;
    if (k > 1)
    {
      new_shapes = new Shape*[k - 1];
    }

    for (size_t i = 0, j = 0; i < k; ++i)
    {
      if (i != pos)
      {
        new_shapes[j++] = shapes[i];
      }
    }

    delete shapes[pos];
    delete[] shapes;
    shapes = new_shapes;
    --k;
  }

  void Figure::dropFirst()
  {
    remove(0);
  }

  void Figure::dropLast()
  {
    remove(k - 1);
  }

  void Figure::clear()
  {
    for (size_t i = 0; i < k; ++i)
    {
      delete shapes[i];
    }

    delete[] shapes;
    shapes = nullptr;
    k = 0;
  }

  size_t Figure::size() const
  {
    return k;
  }

  bool Figure::empty() const
  {
    return k == 0;
  }
}
