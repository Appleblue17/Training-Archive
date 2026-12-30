#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=3e6+10;
int n, m;
ll a[N];
ll b[N];
int lin[N], nxt[N], to[N], tot; ll c[N];
void in(int x, int y, ll z){
    nxt[++tot]=lin[x]; lin[x]=tot; to[tot]=y; c[tot]=z;
}
int idx;
int dfn[N], low[N], timer, top; bool bri[N], vis[N];
void tarjan(int x, int eid){
    dfn[x]=low[x]=++timer;
    for(int i=lin[x]; i; i=nxt[i]){
        int y=to[i];
        if(!dfn[y]){
            tarjan(y, i);
            low[x]=min(low[x], low[y]);
            if(dfn[x]<low[y]){
                bri[i]=bri[i^1]=1;
            }
        }
        else if(i!=(eid^1)){
            low[x]=min(low[x], dfn[y]);
        }
    }
}
int col[N];
typedef pair<int, ll> pii;
#define fi first
#define se second
#define ep emplace_back
vector<pii> e[N];
void dfs(int x){
    vis[x]=1; col[x]=idx; b[idx]+=a[x];
    for(int i=lin[x]; i; i=nxt[i]){
        if(bri[i]) continue;
        int y=to[i]; if(!vis[y]) dfs(y);
    }
}
bool flg;
void work(int x, int fa){
    for(auto [y, z]:e[x]) if(y!=fa){
        work(y, x);
        if(abs(b[y])>z) {
            // printf("%d %d %lld %lld\n", x, y, a[0], b[y]);
            flg=0;
        }
        b[x]+=b[y];
    }
}
void solve(){
    scanf("%d%d", &n, &m);
    for(int i=1; i<=n; ++i){
        dfn[i]=0; vis[i]=0; lin[i]=0;
    }
    for(int i=1; i<=idx; ++i) {
        b[i]=0; e[i].clear();
    }
    for(int i=1; i<=tot; ++i) bri[i]=0;
    tot=1; idx=0; timer=0;
    
    
    for(int i=1; i<=n; ++i) scanf("%lld", &a[i]);
    
    for(int i=1; i<=m; ++i){
        int x, y; ll z;
        scanf("%d%d%lld", &x, &y, &z);
        in(x, y, z); in(y, x, z);
    }
    for(int i=1; i<=n; ++i) if(!dfn[i]) tarjan(i, 0);
    for(int i=1; i<=n; ++i) if(!vis[i]) ++idx, dfs(i);
    for(int x=1; x<=n; ++x){
        for(int i=lin[x]; i; i=nxt[i]){
            if(!bri[i]) continue;
            int y=to[i];
            e[col[x]].ep(col[y], c[i]);
        }
    }
    // for(int i=1; i<=idx; ++i) printf("%d ", b[i]);
    // putchar('\n');
    flg=1;
    work(1, 0);
    if(flg) printf("TAK\n");
    else printf("NIE\n");
}
signed main(){
    int T; scanf("%d", &T);
    while(T--){
        solve();
    }
}