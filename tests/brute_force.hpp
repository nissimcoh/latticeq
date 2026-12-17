#pragma once
#include <cmath>
#include <cstddef>
#include <limits>
#include <span>
#include <vector>

#include "latticeq/lattice.hpp"

namespace latticeq::testing {

inline double dist2(std::span<const double> a, std::span<const double> b) {
  double d = 0.0;
  for (std::size_t i = 0; i < a.size(); ++i) d += (a[i] - b[i]) * (a[i] - b[i]);
  return d;
}

// Smallest squared distance from x to an integer lattice point in the box
// round(x) +- radius. Fine for small n; the nearest point is always inside
// for Z^n and D_n with radius 2.
template <Lattice L>
double brute_force_min_dist2(const L& lattice, std::span<const double> x, int radius = 2) {
  const std::size_t n = x.size();
  std::vector<int> offset(n, -radius);
  std::vector<double> p(n);
  double best = std::numeric_limits<double>::infinity();
  while (true) {
    for (std::size_t i = 0; i < n; ++i) p[i] = std::round(x[i]) + offset[i];
    if (lattice.contains(p)) best = std::min(best, dist2(x, p));
    std::size_t k = 0;  // odometer increment over the box
    while (k < n && offset[k] == radius) offset[k++] = -radius;
    if (k == n) break;
    ++offset[k];
  }
  return best;
}

}  // namespace latticeq::testing
