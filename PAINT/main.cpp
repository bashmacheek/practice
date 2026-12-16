#include "paint.hpp"
#include <exception>
#include <iostream>

int main()
{
  using namespace kotyurgina;
  constexpr size_t SIZE = 5;
  IDraw* shps[SIZE] = {};
  p_t* dots = nullptr;
  char* cnv = nullptr;
  int result = 0;
  try {
    shps[0] = new Pt(p_t{-2, -1}, '@');
    shps[1] = new Section(p_t{-1, 0}, p_t{12, 0}, '-');
    shps[2] = new Section(p_t{2, -2}, p_t{2, 7}, '|');
    shps[3] = new Section(p_t{-1, 5}, p_t{12, 5}, '=');
    shps[4] = new Pt(p_t{9, 3}, 'o');
    size_t size = 0;
    points(shps, SIZE, &dots, size);
    const frame_t fr = frame(dots, size);
    cnv = canvas(fr);
    draw(fr, cnv, shps, SIZE);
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
