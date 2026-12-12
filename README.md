# Warhammer Storm · Contacts 2.0

[Demoscene](https://github.com/labaznov?tab=repositories&q=topic%3Ademoscene) · [Storm](https://github.com/labaznov/warhammer-storm) · [Motion](https://github.com/labaznov/warhammer-storm-motion) · [Materials](https://github.com/labaznov/warhammer-storm-materials) · [Characters](https://github.com/labaznov/warhammer-storm-characters) · [Environment](https://github.com/labaznov/warhammer-storm-environment)

## Version 2.0

The fitted wardrobe moves the leader's pack and adds a raised contact volume under its upper louvres. Each moving shoulder deforms wool with an ellipsoid fitted to the armoured shell. The default outfit exposes both pauldrons. Set `hood` and `shawl` on a wardrobe to select alternate clothing when rendering through the Characters kit. The low-level collision and pressure functions are unchanged.

The optional assembly uses the 2.0 Motion package. The standalone example and tests need only this checkout.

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
