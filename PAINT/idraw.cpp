#include "idraw.hpp"

char kotyurgina::IDraw::glyph() const
{
  return '*';
}

namespace {
  template< class T >
  T* extend(const T* a, size_t size, size_t extra)
  {
    T* result = new T[size + extra];
    try {
      for (size_t i = 0; i < size; ++i) {
        result[i] = a[i];
      }
    } catch (...) {
      delete [] result;
      throw;
    }
    return result;
  }
}

void kotyurgina::clear(IDraw** shps, size_t size)
{
  for (size_t i = 0; i < size; ++i) {
    delete shps[i];
  }
}

void kotyurgina::points(const IDraw* const* shps, size_t count,
 p_t** pts, size_t& size)
{
  p_t* result = nullptr;
  size_t used = 0, capacity = 0;
  try {
    for (size_t i = 0; i < count; ++i) {
      const p_t first = shps[i]->begin();
      p_t curr = first;
      do {
        if (used == capacity) {
          const size_t extra = capacity == 0 ? 1 : capacity;
          p_t* tmp = extend(result, used, extra);
          delete [] result;
          result = tmp;
          capacity += extra;
        }
        result[used++] = curr;
        curr = shps[i]->next(curr);
      } while (curr != first);
    }
  } catch (...) {
    delete [] result;
    throw;
  }
  *pts = result;
  size = used;
}

void kotyurgina::points(const IDraw& shp, p_t** pts, size_t& size)
{
  const IDraw* shps[] = {&shp};
  points(shps, 1, pts, size);
}
