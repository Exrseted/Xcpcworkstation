#pragma once
#include "geo-vec/code.hpp"
db get_angle(vec P,vec A,vec B) {
    vec PA=A-P,PB=B-P;
    db angle=atan2(PA*PB,PA&PB);
    return abs(angle);
}
