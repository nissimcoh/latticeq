# latticeq

Fast lattice quantization in modern C++: nearest-point decoders for classic
lattices, with Monte Carlo tools for quantization error.

## Status

Week 1: Z^n and D_n, with tests and a normalized second moment estimator.

## Quick start

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

```cpp
#include "latticeq/dn.hpp"

latticeq::Dn d4(4);
std::vector<double> x{0.6, 0.1, -1.2, 2.4}, q(4);
d4.nearest(x, q);  // q is the closest point of D_4 to x
```

## Supported lattices

| Lattice | Decoder | Cost |
| --- | --- | --- |
| Z^n | coordinate rounding | O(n) |
| D_n | Conway–Sloane (round, then fix parity) | O(n) |

## Validation

| Lattice | G (this library, 10^6 samples) | G (literature) |
| --- | --- | --- |
| Z^n | ~0.0833 | 1/12 |
| D_4 | ~0.0766 | 0.076603 |

## Build options

- `LATTICEQ_BUILD_TESTS` (ON): build the GoogleTest suite.
- `LATTICEQ_SANITIZE` (OFF): build the tests with AddressSanitizer and UBSan.
