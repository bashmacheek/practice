#include "pod_point.hpp"

bool kotyurgina::operator==(p_t a, p_t b)
{
  return a.x == b.x && a.y == b.y;
}
bool kotyurgina::operator!=(p_t a, p_t b)
{
  return !(a == b);
}
