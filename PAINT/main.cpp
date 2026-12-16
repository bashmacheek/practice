#include "paint.hpp"
#include <iostream>
#include <stdexcept>

namespace kotyurgina {
  struct Pt: IDraw {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
  private:
    p_t a_;
  };
  struct Section: IDraw {
    Section(p_t a, p_t b);
    p_t begin() const override;
    p_t next(p_t curr) const override;
  private:
    p_t a_;
    p_t b_;
  };
}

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

int main()
{
  using namespace kotyurgina;
  constexpr size_t SIZE = 5;
  IDraw* shps[SIZE] = {};
  p_t* dots = nullptr;
  char* cnv = nullptr;
  int result = 0;
  try {
    shps[0] = new Pt(p_t{-2, -1});
    shps[1] = new Section(p_t{-1, 0}, p_t{12, 0});
    shps[2] = new Section(p_t{2, -2}, p_t{2, 7});
    shps[3] = new Section(p_t{-1, 5}, p_t{12, 5});
    shps[4] = new Pt(p_t{9, 3});
    size_t size = 0;
    points(shps, SIZE, &dots, size);
    const frame_t fr = frame(dots, size);
    cnv = canvas(fr);
    draw(fr, cnv, dots, size);
    out(std::cout, fr, cnv);
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    result = 1;
  } catch (...) {
    std::cerr << "Drawing failed\n";
    result = 1;
  }
  delete [] dots;
  delete [] cnv;
  clear(shps, SIZE);
  return result;
}
