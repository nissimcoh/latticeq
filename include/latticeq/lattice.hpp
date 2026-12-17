#pragma once
#include <concepts>
#include <cstddef>
#include <span>

namespace latticeq {

// Every lattice in the library satisfies this concept:
//   dim()               the dimension n
//   nearest(x, out)     writes the lattice point closest to x into out
//   contains(p)         true if p is a lattice point (used by the tests)
//   volume()            the volume of a fundamental cell, det(Lambda)
template <class L>
concept Lattice = requires(const L& l, std::span<const double> x, std::span<double> out) {
  { l.dim() } -> std::convertible_to<std::size_t>;
  { l.nearest(x, out) } -> std::same_as<void>;
  { l.contains(x) } -> std::same_as<bool>;
  { l.volume() } -> std::convertible_to<double>;
};

}  // namespace latticeq
