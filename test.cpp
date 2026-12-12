#include <cassert>
#include "pressure.hpp"
using namespace gear;

int main(){
    // Demoscene §2. Heavy fixtures cede less space and locks never move.
    Body fixed({0,0,0},.1,Kind::Steel,0.,0.);
    Body freepart({.17,0,0},.1,Kind::Brass,1.,.04);
    assert(resolve(fixed,freepart)<1e-10);
    assert(fixed.center.x==0. && abs(freepart.center.x-.2)<1e-10);
    Body a({0,0,0},.105,Kind::Steel,.32,.034);
    Body b({.155,0,0},.076,Kind::Brass,.93,.079);
    assert(resolve(a,b)<1e-10);
    assert(len(a.center-a.anchor)<len(b.center-b.anchor));
    Body edge({0,0,0},.11,Kind::Steel,.25,.005);
    assert(resolve(fixed,edge)>.204);
    F disk{};
    assert(tack({0,0,.007},disk,disk,.03,Kind::Wool,.02).z<=-.006);
    V p{.09,0,0},r{.1,.1,.1};
    assert(press(p,disk,disk,r,Kind::Canvas,.01,.004).x>=.1);
    auto release=[&](double t){return press(p,disk.at({-.2,0,0}),disk,r,Kind::Wool,t,.005).x;};
    assert(release(.012)>release(.2));
}
