#pragma once
#include <stdexcept>

namespace gear {
enum class Kind { Steel, Brass, Leather, Wool, Canvas };

// Representative piece mass in kg, recovery in seconds, other responses normalized.
struct Material {
    double mass, compliance, recovery, friction, restitution;
};

inline constexpr Material matter(Kind kind){
    switch(kind){
        case Kind::Steel:   return {1.65,  0., .037, .32, .16};
        case Kind::Brass:   return { .38,  0., .029, .39, .12};
        case Kind::Leather: return { .49, .22, .068, .51, .07};
        case Kind::Wool:    return { .21, .91, .190, .73, .02};
        case Kind::Canvas:  return { .32, .64, .105, .58, .04};
    }
    throw std::invalid_argument("Unknown equipment material");
}
}
