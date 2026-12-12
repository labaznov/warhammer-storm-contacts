# Warhammer Storm · Contacts

[Demoscene](https://github.com/labaznov?tab=repositories&q=topic%3Ademoscene) · [Warhammer Storm](https://github.com/labaznov/warhammer-storm) · [Materials](https://github.com/labaznov/warhammer-storm-materials) · [Motion](https://github.com/labaznov/warhammer-storm-motion)

A steel pauldron and a brass flask on a short strap meet as an animated runner leans forward. The example computes how far each mount moves, then presses wool under a clasp.

Include [pressure.hpp](pressure.hpp) in one translation unit. Positions and travel are in metres, time is in seconds. A copy of the material presets and the vector helpers are included for standalone use.

- [Rigid contacts](contact.hpp) use spherical proxies. `gear::resolve(a,b)` returns the residual overlap after one pass. Each part's share is proportional to mounting mobility divided by mass. A fixed part has zero mobility. Travel limits hand remaining correction to the other part.
- [Cloth pressure](pressure.hpp) uses an oriented ellipsoid and a flat disc. `press` keeps a point outside the moving volume. `tack` presses it under the disc. Pass the previous transform in the same root space. The previous imprint decays with the fabric's recovery time.
- [Wardrobe](wardrobe.hpp) is the optional assembled example. It integrates six bodies in torso space with a 120 Hz timestep and 48 steps of history. Sampling a frame twice produces the same result. It uses the motion repository as a sibling. This is a reduced model with bounded travel. It does not solve general triangle contacts or cloth self-collision.

To use the full assembly, clone the motion repository alongside this checkout. Use one copy of the shared math helpers.

```cpp
#include "pressure.hpp"
#include "../warhammer-storm-motion/motion.hpp"
#include "wardrobe.hpp"

int main(){
    Motion run(7.3,0);
    loadout::Wardrobe equipment(run);
    return equipment.fit.gap > .0006;
}
```

## Run locally

Use a C++20 compiler. The example and regression checks run offline without a graphics driver. In a Visual Studio Developer Command Prompt run

```bat
cl /nologo /std:c++20 /EHsc /O2 example.cpp
example.exe
cl /nologo /std:c++20 /EHsc /O2 test.cpp
test.exe
```

With a Unix C++ compiler run

```sh
c++ -std=c++20 -O2 example.cpp -o example && ./example
c++ -std=c++20 -O2 test.cpp -o test && ./test
```

## License

[MIT](LICENSE) covers the original software. This independent demoscene project has no official affiliation with the owners of the fictional setting.
