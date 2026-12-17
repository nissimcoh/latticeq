#include <gtest/gtest.h>

#include <random>
#include <vector>

#include "brute_force.hpp"
#include "latticeq/dn.hpp"

using latticeq::Dn;

TEST(Dn, FixesOddSum) {
  Dn d(2);
  // Rounding gives (1, 0), whose sum is odd. Coordinate 0 has the larger
  // rounding error (0.4), so it is rounded the other way: 1 -> 0.
  std::vector<double> x{0.6, 0.1}, q(2);
  d.nearest(x, q);
  EXPECT_EQ(q, (std::vector<double>{0.0, 0.0}));
}

TEST(Dn, MatchesBruteForce) {
  std::mt19937_64 rng(2);
  std::uniform_real_distribution<double> unif(-5.0, 5.0);
  for (std::size_t n = 2; n <= 5; ++n) {
    Dn d(n);
    std::vector<double> x(n), q(n);
    for (int t = 0; t < 2000; ++t) {
      for (auto& v : x) v = unif(rng);
      d.nearest(x, q);
      ASSERT_TRUE(d.contains(q));
      ASSERT_LE(latticeq::testing::dist2(x, q),
                latticeq::testing::brute_force_min_dist2(d, x) + 1e-12);
    }
  }
}
