#include "idraw_section.hpp"
#include <stdexcept>

kotyurgina::Section::Section(p_t a, p_t b):
  a_{a},
  b_{b}
{
  if ((a.x != b.x && a.y != b.y) || a.x > b.x || a.y > b.y) {
    throw std::invalid_argument("Invalid segment");
  }
}
kotyurgina::p_t kotyurgina::Section::begin() const
{
  return a_;
}
kotyurgina::p_t kotyurgina::Section::next(p_t curr) const
{
  if (curr == b_) {
    return a_;
  }
  if (a_.y == b_.y) {
    ++curr.x;
  } else {
    ++curr.y;
  }
  return curr;
}
