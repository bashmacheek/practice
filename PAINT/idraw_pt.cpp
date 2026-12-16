#include "idraw_pt.hpp"

kotyurgina::Pt::Pt(p_t t, char ch):
  a_{t},
  ch_{ch}
{}
kotyurgina::p_t kotyurgina::Pt::begin() const
{
  return a_;
}
kotyurgina::p_t kotyurgina::Pt::next(p_t) const
{
  return a_;
}

char kotyurgina::Pt::glyph() const
{
  return ch_;
}
