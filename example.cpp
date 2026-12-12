#include <iostream>
#include "pressure.hpp"

int main(){
    using namespace gear;
    Body pauldron({0,0,0},.145,Kind::Steel,.32,.034);
    Body canteen({.19,0,0},.071,Kind::Brass,.93,.079);
    double gap=resolve(pauldron,canteen);
    std::cout << "Displacements in mm (shoulder, flask), residual in mm\n"
              << 1000*len(pauldron.center-pauldron.anchor) << ' '
              << 1000*len(canteen.center-canteen.anchor) << ' ' << gap*1000 << '\n';
    F plate{};
    V seam=tack({.014,0,.005},plate,plate,.04,Kind::Wool,1./120.);
    std::cout << "Fastened fabric depth in mm " << -seam.z*1000 << '\n';
}
