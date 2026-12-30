#include <bits/stdc++.h>
using namespace std;
#define int long long
#define mp make_pair
#define fi first
#define se second
const int N=1e6;
int n,k,x[N],A[N];

vector<int> a[2];
set<int> s[2];
vector<pair<int,int> > b;

signed main(){
    cin>>n>>k;
    for(int i=1;i<=n;i++){
        int b,c,d,e;
        scanf("%lld%lld%lld%lld%lld",&x[i],&b,&c,&d,&e);
        A[i] = (b+c+d+e)*N-i;
        a[x[i]].push_back(A[i]);
    }
    
    sort(a[0].begin(),a[0].end());
    sort(a[1].begin(),a[1].end());
    int l0 = a[0].size(),l1 = a[1].size();
    for(int i=0;i<l0;i++){
        int v = a[0][i];
        s[0].insert(v + (l0-i)*N);
    }
    for(int i=0;i<l1;i++){
        int v = a[1][i];
        //printf("s1 insert %lld\n",v + (n-i)*N);
        s[1].insert(v + (n-i)*N);
    }
    for(int i=l0-1;i>=0;i--){
        int v = a[0][i];
        auto it = s[0].end();
        it--;
        b.push_back(mp(*it - (l0-1-i)*N,0));
        s[0].erase(v + (l0-i)*N);
    }
    for(int i=0;i<l1;i++){
        int v = a[1][i];
        b.push_back(mp(*s[1].begin() + i*N,1));
        s[1].erase(v + (n-i)*N);
    }
    
    sort(b.begin(),b.end());
    
    int ans=0,cur = a[1].size(),cn = n;
    if(n == k)ans = cur;
    for(auto u:b){//update ans after update
        //printf("%lld %lld\n",u.fi,u.se);
        cn--;
        if(u.se == 1)cur--;
        if(cn == k){
            ans = cur;
        }
    }
    
    printf("%lld\n",ans);
    
}