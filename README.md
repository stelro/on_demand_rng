# OnDemandRNG

*Tiny, header-only C++20 library providing an STL-compatible lazy RNG iterator.*

Simply copy the single header into your project.
No external dependencies beyond the C++ standard library.

## Usage

```cpp
#include "rng.hpp"
#include <iostream>

int main() {
    // Generate 10 random floats between -1.0 and 1.0
    RNG<float> rng(10, -1.0f, 1.0f);
    for (auto x : rng) {
        std::cout << x << ' ';
    }
    std::cout << '\n';

    std::vector<int> v;
    RNG<int> rng(20, 1, 100);

    // Fill a vector using std::copy
    std::copy(rng.begin(), rng.end(), std::back_inserter(v));
    return 0;
}
```
Author: Rostislav Stelmach (stelmach.ro@gmail.com)

## License

Distributed under the MIT License. See [LICENSE](LICENSE) for details.

