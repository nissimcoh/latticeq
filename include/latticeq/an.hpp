#pragma once
#include <cassert>
#include <cmath>
#include <cstddef>
#include <span>
#include <algorithm>
#include <vector>

#include "latticeq/lattice.hpp"


namespace latticeq {

class An {
 public:
    explicit An(std::size_t n) : n_(n) { assert(n >= 1); }
    
    [[nodiscard]] std::size_t dim() const noexcept { return n_; }
    [[nodiscard]] double volume() const noexcept { return std::sqrt(static_cast<double>(n_ + 1)); }

    void nearest(std::span<const double> x, std::span<double> out) const {
        assert(x.size() == n_ + 1 && out.size() == n_ + 1);
        double mean = 0.0;
        for (std::size_t i = 0; i < n_ + 1; i++){
            mean += x[i];
        }
        mean /= (n_ + 1);
        std::vector<double> delta(n_ + 1);
        double out_sum = 0.0;
        for (std::size_t i = 0; i < n_ + 1; i++){
            double y = x[i] - mean;
            out[i] = std::round(y);
            delta[i] = y - out[i];
            out_sum += out[i];
        }
        long long Delta = std::llround(out_sum);
        while (Delta > 0) {
            std::size_t best = 0;
            for (std::size_t i = 1; i < n_ + 1; i++) {
                if (delta[i] < delta[best]) best = i;
            }
            out[best] -= 1.0;
            delta[best] += 1.0;
            Delta--;
        }
        while (Delta < 0) {
            std::size_t best = 0;
            for (std::size_t i = 1; i < n_ + 1; i++) {
                if (delta[i] > delta[best]) best = i;
            }
            out[best] += 1.0;
            delta[best] -= 1.0;
            Delta++;
        }
  }

[[nodiscard]] bool contains(std::span<const double> p) const {
    if (p.size() != n_ + 1){
        return false;
    }
    double sum_all = 0.0;
    for (std::size_t i = 0; i < n_ + 1; i++){
        if (p[i] != std::round(p[i])){
            return false;
        }
        sum_all += p[i];
    }
    return (sum_all == 0.0);
}

 private:
  std::size_t n_;
};

static_assert(Lattice<An>);

}  // namespace latticeq