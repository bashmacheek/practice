#include <cstddef>
#include <cassert>
#include <stdexcept>

namespace kotyurgina {
  struct p_t { int x, y; };
  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };
  bool operator!=(p_t, p_t);
  bool operator==(p_t, p_t);
  template< class T >
  T* extend(const T* a, size_t sz, size_t d) {
    T* r = new T[sz + d];
    for (size_t i = 0; i < sz; ++i) {
      try {
        r[i] = a[i];
      } catch (...) {
        delete [] r;
        throw;
      }
    }
    return r;
  }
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
  void points(const IDraw& shp, p_t** pts, size_t& sz);
}

bool kotyurgina::operator!=(p_t a, p_t b)
{
  return a.x != b.x || a.y != b.y;
}

bool kotyurgina::operator==(p_t a, p_t b)
{
  return a.x == b.x && a.y == b.y;
}

void kotyurgina::points(const IDraw& shp, p_t** pts, size_t& sz)
{
  p_t first = shp.begin();
  size_t cap_res = 1, sz_res = 0;
  p_t* res = new p_t[cap_res];
  do {
    if (sz_res == cap_res) {
      try {
        p_t* tmp = extend(res, sz_res, sz_res);
        delete [] res;
        res = tmp;
        cap_res *= 2;
      } catch (...) {
        delete [] res;
        throw;
      }
    }
    res[sz_res++] = first;
    first = shp.next(first);
  } while (shp.begin() != first);
  sz = sz_res;
  *pts = res;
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

int main() {
  using namespace kotyurgina;
  IDraw* shp = new Pt(p_t{1, 2});
  p_t* dots[1] = {};
  size_t sz = 0;
  try {
    points(*shp, dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }
  assert(sz == 1 && "bad points extraction");
  assert((dots[0][0] == p_t{1, 2}) && "bad point inside");
  delete [] dots[0];
  delete shp;

  const Section hor(p_t{1, 2}, p_t{5, 2});
  p_t* hor_dots = nullptr;
  size_t hor_sz = 0;
  points(hor, &hor_dots, hor_sz);
  assert(hor_sz == 5);
  assert((hor_dots[0] == p_t{1, 2}));
  assert((hor_dots[1] == p_t{2, 2}));
  assert((hor_dots[2] == p_t{3, 2}));
  assert((hor_dots[3] == p_t{4, 2}));
  assert((hor_dots[4] == p_t{5, 2}));
  delete [] hor_dots;

  const Section vert(p_t{2, 1}, p_t{2, 5});
  p_t* vert_dots = nullptr;
  size_t vert_sz = 0;
  points(vert, &vert_dots, vert_sz);
  assert(vert_sz == 5);
  assert((vert_dots[0] == p_t{2, 1}));
  assert((vert_dots[1] == p_t{2, 2}));
  assert((vert_dots[2] == p_t{2, 3}));
  assert((vert_dots[3] == p_t{2, 4}));
  assert((vert_dots[4] == p_t{2, 5}));
  delete [] vert_dots;
}
