#pragma once
struct cp{
    db x,y;
    cp (db _=0,db __=0):x(_),y(__){};
    inline cp operator-(const cp&other)const{
        return {x-other.x,y-other.y};
    }
    inline cp operator+(const cp&other)const{
        return {x+other.x,y+other.y};
    }
    inline cp operator*(const cp&other)const{
        return {x*other.x-y*other.y,x*other.y+y*other.x};
    }
    inline cp operator/(const cp&other)const{
        db t=other.x*other.x+other.y*other.y;
        return {(x*other.x+y*other.y)/t,
                (y*other.x-x*other.y)/t};
    }
};
