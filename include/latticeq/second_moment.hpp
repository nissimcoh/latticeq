#pragma once
#include <cmath>
#include <cstddef>
#include <random>
#include <vector>

#include "latticeq/lattice.hpp"

namespace latticeq {

// Monte Carlo estimate of the normalized second moment
//   G(L) = E||x - Q(x)||^2 / (n * V^(2/n)),
// with x uniform over a box [0, period)^n. The box must be a fundamental
// domain of period*Z^n, which must be a sublattice of L (period 1 for Z^n,
// 2 for D_n), so that the error x - Q(x) is uniform over the Voronoi cell.
template <Lattice L>
double estimate_G(const L& lattice, double period, std::size_t samples, unsigned seed) {
  const std::size_t n = lattice.dim();
  std::mt19937_64 rng(seed);
  std::uniform_real_distribution<double> unif(0.0, period);
  std::vector<double> x(n), q(n);
  double total = 0.0;
  for (std::size_t s = 0; s < samples; ++s) {
    for (auto& v : x) v = unif(rng);
    lattice.nearest(x, q);
    for (std::size_t i = 0; i < n; ++i) total += (x[i] - q[i]) * (x[i] - q[i]);
  }
  const double mse = total / static_cast<double>(samples);
  const double nd = static_cast<double>(n);
  return mse / (nd * std::pow(lattice.volume(), 2.0 / nd));
}

}  // namespace latticeq
