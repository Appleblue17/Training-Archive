#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll, ll> pll;
#define fi first
#define se second
#define mapa make_pair
const int N=1e6+5;
const int B=3000;
// const int B=4;
const ll inf=1e18;
int n, m;
int a[N], q[N];
ll s[N];
ll ans[N];
namespace task1{
    void solve(){
        for(int i=1; i<=B&&i<=n; ++i){
            ll mx=-1e18;
            for(int j=i; j<=n; ++j){
                mx=max(mx, s[j]-s[j-i]);
            }
            for(int j=1; j<=m; ++j){
                ans[j]=max(ans[j], mx+1ll*i*q[j]);
            }
        }
    }
}
int lis[N], len;
int rk[N];
struct tree{
    
    int mx[N<<2];
    pll seg[N];
    int cnt;
    ll calc(int id, int x){
        return seg[id].fi*lis[x]+seg[id].se;
    }
    void upd(int p, int l, int r, int x){
        int mid=(l+r)>>1, &y=mx[p];
        if(calc(x, mid)>calc(y, mid)) swap(x, y);
        if(calc(x, l)>calc(y, l)) upd(p<<1, l, mid, x);
        if(calc(x, r)>calc(y, r)) upd(p<<1|1, mid+1, r, x);
    }
    ll get(int p, int l, int r, int x){
        if(r<x||x<l) return -inf;
        int mid=(l+r)>>1;
        ll ret=calc(mx[p], x);
        if(l==r) return ret;
        return max(ret, max(get(p<<1, l, mid, x), get(p<<1|1, mid+1, r, x)));
    }
};
namespace task2{
    tree Tmn, Tmx;
    void solve(){
        for(int i=1; i<=m; ++i) lis[i]=q[i];
        sort(lis+1, lis+m+1);
        len=unique(lis+1, lis+m+1)-lis-1;
        for(int i=1; i<=m; ++i){
            rk[i]=lower_bound(lis+1, lis+len+1, q[i])-lis;
        }
        for(int i=1; i<=len*4; ++i) Tmn.mx[i]=0;
        Tmx.cnt=Tmn.cnt=0;
        Tmx.seg[0]=mapa(0, -inf);
        Tmn.seg[0]=mapa(0, -inf);
        for(int l=0, r=B-1; l<=n; l+=B, r+=B){
            r=min(r, n);
            for(int i=1; i<=len*4; ++i) Tmx.mx[i]=0;
            for(int i=l; i<=r; ++i){
                Tmx.seg[++Tmx.cnt]=mapa(i, s[i]);
                Tmx.upd(1, 1, len, Tmx.cnt);
            }
            for(int i=1; i<=m; ++i){
                ll cur=Tmx.get(1, 1, len, rk[i]);
                cur+=Tmn.get(1, 1, len, rk[i]);
                ans[i]=max(ans[i], cur);
            }
            for(int i=l; i<=r; ++i){
                Tmn.seg[++Tmn.cnt]=mapa(-i, -s[i]);
                Tmn.upd(1, 1, len, Tmn.cnt);
            }
        }
    }
}
void solve(){
    scanf("%d%d", &n, &m);
    for(int i=1; i<=n; ++i){
        scanf("%d", &a[i]);
        s[i]=s[i-1]+a[i];
    }
    for(int i=1; i<=m; ++i){
        scanf("%d", &q[i]);
        ans[i]=-inf;
    }
    task1::solve();
    task2::solve();
    for(int i=1; i<=m; ++i){
        printf("%lld ", ans[i]);
    }
    putchar('\n');
}
int main(){
    // freopen("E.out", "w", stdout);
    int T;
    scanf("%d", &T);
    while(T--){
        solve();
    }
    
    
}