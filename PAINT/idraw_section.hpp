#ifndef IDRAW_SECTION_HPP
#define IDRAW_SECTION_HPP
#include "idraw.hpp"

namespace kotyurgina {
  struct Section: IDraw {
    Section(p_t a, p_t b);
    p_t begin() const override;
    p_t next(p_t curr) const override;
  private:
    p_t a_;
    p_t b_;
  };}
#endif
