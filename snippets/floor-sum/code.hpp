#pragma once
inline int sol(int a,int b,int c,int n){
    //solve sigma {i: 0->n} floor((a*i+b)/c)
    if(a>=c||b>=c)
        return n*(n+1)/2*(a/c)+(n+1)*(b/c)
                +sol(a%c,b%c,c,n);//不能漏括号 
    int m=(a*n+b)/c;
    if(!m) return 0;
    return n*m-sol(c,c-b-1,a,m-1);
}
