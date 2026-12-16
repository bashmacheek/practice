#ifndef IDRAW_PT_HPP
#define IDRAW_PT_HPP
#include "idraw.hpp"

namespace kotyurgina {
  struct Pt: IDraw {
    explicit Pt(p_t t, char ch = '*');
    p_t begin() const override;
    p_t next(p_t) const override;
    char glyph() const override;
  private:
    p_t a_;
    char ch_;
  };
}
#endif
