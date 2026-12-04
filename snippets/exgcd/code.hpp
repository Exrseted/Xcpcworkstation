#pragma once
//solve ax+by=gcd(a,b) 
inline void exgcd(int a,int b,int &x,int &y){//|x| \le b,|y| \le a
    if(!b){
        x=1;y=0;return;
    }
    exgcd(b,a%b,x,y);
    int t=x;
    x=y;y=t-a/b*y;
}
