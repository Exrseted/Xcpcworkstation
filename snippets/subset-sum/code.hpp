#pragma once
//a[1..n]均为正整数,返回dp[x]:凑出和x的最早下标i,不可达为inf(需inf>n)
vector<int> subset_sum(const vector<int>&a,int n){
    int s=0;
    fu(i,1,n)s+=a[i];
    vector<int>dp(s+1,inf);
    dp[0]=0;
    if(!n)return dp;
    dp[a[1]]=1;
    vector<int>old={a[1]},nw;
    int m=a[1];
    fu(i,2,n){
        nw.clear();
        for(int p:old){
            for(int x:{p+a[i-1],m+a[i]-p}){
                while(x>=a[i]&&x<=m+a[i]&&dp[x]==inf&&dp[x-a[i]]<i){
                    nw.push_back(x);
                    dp[x]=i;
                    x+=a[i-1];
                }
            }
        }
        old.swap(nw);
        m+=a[i];
    }
    return dp;
}
