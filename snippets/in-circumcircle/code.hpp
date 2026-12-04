#pragma once
#include "geo-vec/code.hpp"
int in_cir(vec A,vec B,vec C,vec D){
    int tmp=(B-A)*(C-A);
    if(tmp==0) return 0; 
    vec ad=A-D,bd=B-D,cd=C-D;
    int det=ad.len()*(bd*cd)-bd.len()*(ad*cd)
            +cd.len()*(ad*bd);
    if(det==0) return 2;
    if(tmp>0)
        return det>=0;
    else 
        return det<=0;
}
