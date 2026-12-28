#include <bits/stdc++.h>
using namespace std;
const int N=1e6+5;
#define int long long
int n, _n, k, m;
signed main(){
    scanf("%lld%lld%lld", &n, &k, &m);
    _n=n;
    set<int> st;
    for(int i=1, x; i<=k; ++i){
        scanf("%lld", &x);
        st.insert(x);
    }
    int cnt=n-(*(st.rbegin()));
    while(st.size()>1){
        int x=*(st.rbegin());
        st.erase(st.find(x));
        int y=*(st.rbegin());
        st.insert(x);
        if(x>2*y){
            st.erase(st.find(x));
            cnt+=min((x+1)/2-y, n-(x/2));
            _n=n=min(n, y);
        }
        else{
            st.insert(__gcd(x, y));
            if(n==_n) n=x-y;
            else n=__gcd(n, x-y);
            while((*st.rbegin())>=2*n){
                int u=*st.rbegin();
                st.erase(st.find(u));
                st.insert(u%n+n);
            }
        }
    }
    cnt+=min(((*st.begin())+1)/2, n);
    // cout<<cnt<<endl;
    int ans=1, pw=2;
    while(cnt){
        if(cnt&1) ans*=pw, ans%=m;
        pw=pw*pw%m; cnt>>=1;
    }
    printf("%lld\n", ans%m);
}