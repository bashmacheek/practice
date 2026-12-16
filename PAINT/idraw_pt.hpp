#ifndef IDRAW_PT_HPP
#define IDRAW_PT_HPP
#include "idraw.hpp"

namespace kotyurgina {
  struct Pt: IDraw {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
  private:
    p_t a_;
  };
}
#endif
