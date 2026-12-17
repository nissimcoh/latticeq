#include <gtest/gtest.h>

#include "latticeq/dn.hpp"
#include "latticeq/second_moment.hpp"
#include "latticeq/zn.hpp"

// Known values: G(Z^n) = 1/12 for every n, G(D_4) = 0.076603 (Conway & Sloane, SPLAG, Table 2.3).
TEST(SecondMoment, IntegerLattice) {
  EXPECT_NEAR(latticeq::estimate_G(latticeq::Zn(4), 1.0, 1'000'000, 7), 1.0 / 12.0, 5e-4);
}

TEST(SecondMoment, D4) {
  EXPECT_NEAR(latticeq::estimate_G(latticeq::Dn(4), 2.0, 1'000'000, 7), 0.076603, 5e-4);
}
