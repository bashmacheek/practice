#ifndef IDRAW_SECTION_HPP
#define IDRAW_SECTION_HPP
#include "idraw.hpp"

namespace kotyurgina {
  struct Section: IDraw {
    Section(p_t a, p_t b, char ch = '-');
    p_t begin() const override;
    p_t next(p_t curr) const override;
    char glyph() const override;
  private:
    p_t a_;
    p_t b_;
    char ch_;
  };}
#endif
