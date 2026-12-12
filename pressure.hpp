#pragma once
#include "contact.hpp"

namespace gear {
// A tangent plane with signed cloth penetration in metres.
struct Pressure {
    V normal;
    double depth;
};

inline Pressure shell(V q,F f,V radii,Material fabric,double allowance){
    V local{dot(q,f.x),dot(q,f.y),dot(q,f.z)};
    V gradient{local.x/(radii.x*radii.x),local.y/(radii.y*radii.y),local.z/(radii.z*radii.z)};
    V n=dot(gradient,gradient)>1e-18?unit(gradient):Z;
    // The ellipsoid lies behind its support plane even for eccentric radii.
    double gap=dot(n,local)-len(n*radii);
    double padding=allowance*(1.-.85*fabric.compliance*sat((allowance-gap)/max(1e-9,2.*allowance)));
    return {f.dir(n),padding-gap};
}

inline double memory(Material fabric,double dt){
    return fabric.compliance*exp(-max(0.,dt)/fabric.recovery);
}

// Both transforms use the same root space. No mutable history between samples.
inline V press(V p,F current,F previous,V radii,Kind textile,double dt,double allowance){
    V a=p-current.o,b=p-previous.o;
    double reach=max({radii.x,radii.y,radii.z})*(1.+allowance/min({radii.x,radii.y,radii.z}));
    if(dot(a,a)>reach*reach&&dot(b,b)>reach*reach)return p;
    Material fabric=matter(textile);
    Pressure hit=shell(a,current,radii,fabric,allowance);
    Pressure old=shell(b,previous,radii,fabric,allowance);
    if(old.depth<=0.)return p+hit.normal*max(0.,hit.depth);

    double decay=memory(fabric,dt);
    V mark=old.normal*(min(old.depth,.016)*decay);
    V motion=current.dir({dot(b,previous.x),dot(b,previous.y),dot(b,previous.z)})-a;
    V slip=motion-hit.normal*dot(motion,hit.normal);
    double grip=fabric.friction*clamp(hit.depth,0.,.012);
    mark=mark+slip*(decay*grip/(len(slip)+grip+1e-9));
    // Enforce clearance last so an old mark cannot pull cloth into a moving piece.
    return p+mark+hit.normal*max(0.,hit.depth-dot(mark,hit.normal));
}

inline double dent(V q,V axis,double z,double radius){
    if(abs(z)>=.10)return 0.;
    double distance=len(q-axis*z);
    return max(0.,z+.007)*(1.-smooth(radius,radius+.035,distance));
}

inline V tack(V p,F disk,F previous,double radius,Kind textile,double dt){
    V a=p-disk.o,b=p-previous.o;
    double z=dot(a,disk.z);
    if(abs(z)>=.10)return p;
    Material fabric=matter(textile);
    double depth=dent(a,disk.z,z,radius);
    double old=dent(b,previous.z,dot(b,previous.z),radius);
    if(old<=0.)return p-disk.z*depth;
    return p-disk.z*max(depth,min(old,.012)*memory(fabric,dt));
}
}
