#include "idraw_render.hpp"
#include <algorithm>
#include <cassert>

void kotyurgina::draw(frame_t fr, char* cnv,
 const IDraw* const* shps, size_t count)
{
  const size_t c = cols(fr);
  std::fill(cnv, cnv + c * rows(fr), '.');
  for (size_t i = 0; i < count; ++i) {
    const IDraw& shp = *shps[i];
    const char ch = shp.glyph();
    const p_t first = shp.begin();
    p_t curr = first;
    do {
      assert(fr.aa.x <= curr.x && curr.x <= fr.bb.x);
      assert(fr.aa.y <= curr.y && curr.y <= fr.bb.y);
      const size_t x = static_cast< size_t >(static_cast< long long >(curr.x) - fr.aa.x);
      const size_t y = static_cast< size_t >(static_cast< long long >(fr.bb.y) - curr.y);
      cnv[y * c + x] = ch;
      curr = shp.next(curr);
    } while (curr != first);
  }
}
