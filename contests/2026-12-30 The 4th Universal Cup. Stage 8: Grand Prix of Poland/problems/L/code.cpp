#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e6;
typedef __float128 ld;
int n, m, k;
int a[N];
bool occ[N];
ll sum[N];
ll mx[N], mn[N];
ll lis[N], tot;
struct dt{
    ld k, b;
}seg[N];
int cnt;
ld calc(int id, int x){
    return seg[id].k/k*lis[x]+seg[id].b;
}
int best[N<<2];
void upd(int p, int l, int r, int x){
    int mid=(l+r)>>1, &y=best[p];
    if(calc(x, mid)<calc(y, mid)) swap(x, y);
    if(calc(x, l)<calc(y, l)) upd(p<<1, l, mid, x);
    if(calc(x, r)<calc(y, r)) upd(p<<1|1, mid+1, r, x);
}
void mdf(int p, int l, int r, int L, int R, int x){
    if(L<=l&&r<=R){
        upd(p, l, r, x);
        return ;
    }
    int mid=(l+r)>>1;
    if(L<=mid) mdf(p<<1, l, mid, L, R, x);
    if(R>mid) mdf(p<<1|1, mid+1, r, L, R, x);
}
ld get(int p, int l, int r, int x){
    if(r<x||x<l) return 1e18;
    int mid=(l+r)>>1;
    ld ret=calc(best[p], x);
    if(l==r) return ret;
    return min(ret, min(get(p<<1, l, mid, x), get(p<<1|1, mid+1, r, x)));
}
signed main(){
    seg[0].b=1e18;
    scanf("%d%d%d", &n, &m, &k);
    for(int i=1; i<=n; ++i) {
        scanf("%d", &a[i]); 
        sum[i]=sum[i-1]+a[i], occ[a[i]]=1;
    }
    multiset<ll> st;
    for(int i=1; i<=n; ++i){
        if(i+k-1<=n){
            st.insert(sum[i+k-1]-sum[i-1]);
        }
        mx[i]=*st.rbegin();
        mn[i]=*st.begin();
        
        if(i>=k){
            st.erase(st.find(sum[i]-sum[i-k]));
        }
    }
    for(int i=1; i<=m; ++i) lis[++tot]=1ll*i*k;
    for(int i=1; i<=n; ++i){
        if(mx[i]>1ll*a[i]*k) lis[++tot]=mx[i];
        if(mn[i]<1ll*a[i]*k) lis[++tot]=mn[i];
    }
    sort(lis+1, lis+tot+1);
    tot=unique(lis+1, lis+tot+1)-lis-1;
    for(int i=1; i<=n; ++i){
        int l=lower_bound(lis+1, lis+tot+1, 1ll*a[i]*k)-lis;
        if(mx[i]>1ll*a[i]*k) {
            int r=lower_bound(lis+1, lis+tot+1, mx[i])-lis;
            ++cnt;
            ld kk=(ld)k/((ld)mx[i]-(ld)a[i]*k);
            seg[cnt]=(dt){kk, -kk*a[i]};
            mdf(1, 1, tot, l, r, cnt);
        }
        if(mn[i]<1ll*a[i]*k) {
            int r=lower_bound(lis+1, lis+tot+1, mn[i])-lis;
            ++cnt;
            ld kk=-(ld)k/((ld)a[i]*k-(ld)mn[i]);
            seg[cnt]=(dt){kk, -kk*a[i]};
            mdf(1, 1, tot, r, l, cnt);
        }
    }
    for(int i=1; i<=m; ++i){
        if(occ[i]) {printf("0\n"); continue;}
        int pos=lower_bound(lis+1, lis+tot+1, 1ll*i*k)-lis;
        ld ans=get(1, 1, tot, pos);
        if(ans>=1e18){
            printf("-1\n");
            continue;
        }
        printf("%.10Lf\n", (long double)ans);
    }
}