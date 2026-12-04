#pragma once
struct vec{
    int x,y;
    vec (int _=0,int __=0):x(_),y(__){};
    inline vec operator-(const vec&other)const{
        return {x-other.x,y-other.y};
    }
    inline vec operator+(const vec&other)const{
        return {x+other.x,y+other.y};
    }
    inline int operator&(const vec&other)const{
        return x*other.x+y*other.y;
    }
    inline int operator*(const vec&other)const{
        return x*other.y-y*other.x;
    }
    inline int len(){
        return x*x+y*y;
    }
};
