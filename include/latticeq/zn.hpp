#pragma once
#include <cassert>
#include <cmath>
#include <cstddef>
#include <span>

#include "latticeq/lattice.hpp"

namespace latticeq {

// The integer lattice Z^n: the nearest point is coordinate-wise rounding.
class Zn {
 public:
  explicit Zn(std::size_t n) : n_(n) {}

  [[nodiscard]] std::size_t dim() const noexcept { return n_; }
  [[nodiscard]] double volume() const noexcept { return 1.0; }

  void nearest(std::span<const double> x, std::span<double> out) const {
    assert(x.size() == n_ && out.size() == n_);
    for (std::size_t i = 0; i < n_; ++i) out[i] = std::round(x[i]);
  }

  [[nodiscard]] bool contains(std::span<const double> p) const {
    for (double v : p)
      if (v != std::round(v)) return false;
    return p.size() == n_;
  }

 private:
  std::size_t n_;
};

static_assert(Lattice<Zn>);

}  // namespace latticeq
