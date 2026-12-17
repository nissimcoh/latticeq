#pragma once
#include <cassert>
#include <cmath>
#include <cstddef>
#include <span>

#include "latticeq/lattice.hpp"

namespace latticeq {

// D_n = { p in Z^n : sum(p) is even }, n >= 2.
// Conway & Sloane, "Fast quantizing and decoding algorithms for lattice
// quantizers and codes" (1982): round every coordinate; if the sum is odd,
// re-round the coordinate with the largest rounding error the other way.
class Dn {
 public:
  explicit Dn(std::size_t n) : n_(n) { assert(n >= 2); }

  [[nodiscard]] std::size_t dim() const noexcept { return n_; }
  [[nodiscard]] double volume() const noexcept { return 2.0; }

  void nearest(std::span<const double> x, std::span<double> out) const {
    assert(x.size() == n_ && out.size() == n_);
    double sum = 0.0;
    std::size_t worst = 0;
    double worst_err = -1.0;
    for (std::size_t i = 0; i < n_; ++i) {
      out[i] = std::round(x[i]);
      sum += out[i];
      const double err = std::abs(x[i] - out[i]);
      if (err > worst_err) {
        worst_err = err;
        worst = i;
      }
    }
    if (std::fmod(std::abs(sum), 2.0) != 0.0) {
      // Move the worst coordinate one step toward x instead of away from it.
      out[worst] += (x[worst] >= out[worst]) ? 1.0 : -1.0;
    }
  }

  [[nodiscard]] bool contains(std::span<const double> p) const {
    if (p.size() != n_) return false;
    double sum = 0.0;
    for (double v : p) {
      if (v != std::round(v)) return false;
      sum += v;
    }
    return std::fmod(std::abs(sum), 2.0) == 0.0;
  }

 private:
  std::size_t n_;
};

static_assert(Lattice<Dn>);

}  // namespace latticeq
