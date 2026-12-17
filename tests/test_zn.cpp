#include <gtest/gtest.h>

#include <random>
#include <vector>

#include "brute_force.hpp"
#include "latticeq/zn.hpp"

using latticeq::Zn;

TEST(Zn, RoundsEachCoordinate) {
  Zn z(3);
  std::vector<double> x{0.4, -1.6, 2.5}, q(3);
  z.nearest(x, q);
  EXPECT_EQ(q, (std::vector<double>{0.0, -2.0, 3.0}));
}

TEST(Zn, MatchesBruteForce) {
  std::mt19937_64 rng(1);
  std::uniform_real_distribution<double> unif(-5.0, 5.0);
  for (std::size_t n = 1; n <= 4; ++n) {
    Zn z(n);
    std::vector<double> x(n), q(n);
    for (int t = 0; t < 2000; ++t) {
      for (auto& v : x) v = unif(rng);
      z.nearest(x, q);
      ASSERT_TRUE(z.contains(q));
      ASSERT_LE(latticeq::testing::dist2(x, q),
                latticeq::testing::brute_force_min_dist2(z, x) + 1e-12);
    }
  }
}
