#ifndef IDRAW_RENDER_HPP
#define IDRAW_RENDER_HPP
#include <cstddef>
#include "idraw.hpp"
#include "pod_frame.hpp"

namespace kotyurgina {
  void draw(frame_t fr, char* cnv, const IDraw* const* shps, size_t count);
}
#endif
