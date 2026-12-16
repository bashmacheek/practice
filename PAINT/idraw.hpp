#ifndef IDRAW_HPP
#define IDRAW_HPP
#include <cstddef>
#include "pod_point.hpp"

namespace kotyurgina {
  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual char glyph() const;
    virtual ~IDraw() = default;
  };
  void clear(IDraw** shps, size_t size);
  void points(const IDraw* const* shps, size_t count, p_t** pts, size_t& size);
  void points(const IDraw& shp, p_t** pts, size_t& size);
}
#endif
