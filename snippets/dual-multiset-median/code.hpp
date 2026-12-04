#pragma once
multiset<int, greater<int>> L;
multiset<int> R;
inline void eval(){//平衡大小
    while(L.size()>R.size()+1){
        int v=*L.begin();
        L.erase(L.begin());
        R.insert(v);
    }
    while(L.size()<R.size()){
        int v=*R.begin();
        R.erase(R.begin());
        L.insert(v);
    }
}
inline void ins(int x){
    if(L.empty()||x<=*L.begin())
        L.insert(x);
    else 
        R.insert(x);
    eval();
}
inline void del(int x){
    if(!L.empty()&&x<=*L.begin())
        L.erase(L.find(x));
    else 
        R.erase(R.find(x));
    eval();
}
inline int f(){//返回下中位数
    if(L.empty()) return 0;
    return *L.begin();
}
