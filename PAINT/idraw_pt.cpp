#include "idraw_pt.hpp"

kotyurgina::Pt::Pt(p_t t):
  a_{t}
{}
kotyurgina::p_t kotyurgina::Pt::begin() const
{
  return a_;
}
kotyurgina::p_t kotyurgina::Pt::next(p_t) const
{
  return a_;
}
