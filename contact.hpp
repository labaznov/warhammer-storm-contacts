#pragma once
#include "shape.hpp"
#include "material.hpp"

namespace gear {
// A rigid sphere carried by a movable mounting, with lengths in metres.
struct Body {
    V anchor, center;
    double radius, mobility, travel;
    Kind kind;

    Body(V center,double radius,Kind kind,double mobility,double travel)
        :anchor(center),center(center),radius(radius),mobility(mobility),travel(travel),kind(kind){}

    // Intersect the separating ray with the travel sphere around the mount.
    double clearance(V direction)const{
        if(mobility==0 || travel==0)return 0;
        V offset=center-anchor;
        double along=dot(offset,direction);
        return max(0.,sqrt(max(0.,along*along+travel*travel-dot(offset,offset)))-along);
    }
};

inline double resolve(Body& a,Body& b){
    V delta=b.center-a.center;
    double distance=len(delta);
    double depth=a.radius+b.radius-distance;
    if(depth<=0)return 0;
    double left=a.mobility/matter(a.kind).mass;
    double right=b.mobility/matter(b.kind).mass;
    if(left+right==0)return depth;

    V normal=distance>0 ? delta*(1./distance) : X;
    double limit=b.clearance(normal);
    // Pass any correction beyond one mount's reach to the other.
    double first=min(a.clearance(normal*(-1.)),max(depth-limit,depth*(left/(left+right))));
    double second=min(limit,max(0.,depth-first));
    if(first>0)a.center=a.center-normal*first;
    if(second>0)b.center=b.center+normal*second;
    return max(0.,depth-first-second);
}
}
