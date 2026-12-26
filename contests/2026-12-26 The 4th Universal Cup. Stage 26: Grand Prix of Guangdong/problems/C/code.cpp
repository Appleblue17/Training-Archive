#pragma GCC optimize(2)
#include<bits/stdc++.h>
using namespace std;
const int N=3005;
int n, m;
typedef bitset<N> bit;
struct edge{
    int x, y, w;
    bool operator <(const edge &t)const{
        return w<t.w;
    }
}e[N];
bit ans[N], pat[N];
vector<pair<int, bit> > tag[N];
vector<pair<int, int> > tr[N];
struct Union{
    int fa[N];
    bit cur[N];
    void clr(){
        for(int i=1; i<=n; ++i) {
            fa[i]=i; 
            cur[i].reset(); cur[i][i]=1;
        }
    }
    int gf(int x){
        if(x==fa[x]) return x;
        return fa[x]=gf(fa[x]);
    }
    void merge(int x, int y, int w){
        x=gf(x); y=gf(y);
        if(x==y) return;
        // cout<<"merge"<<x<<' '<<y<<' '<<w<<endl;
        fa[x]=y; cur[y]|=cur[x]; tr[y].push_back(make_pair(x, w));
    }
}U;
void dfs(int x){
    int it=0;
    bit nxt=pat[x];
    reverse(tag[x].begin(), tag[x].end());
    reverse(tr[x].begin(), tr[x].end());
    for(auto [y, w]:tr[x]){
        while(it<(int)tag[x].size()&&tag[x][it].first>=w){
            nxt|=tag[x][it].second;
            ++it;
        }
        pat[y]|=nxt;
        dfs(y);
    }
    it=0;
    while(it<(int)tag[x].size()){
        pat[x]|=tag[x][it].second;
        ++it;
    }
}
void solve(){
    scanf("%d%d", &n, &m);
    for(int i=1; i<=m; ++i){
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].w);
    }
    e[m+1].w=1e9;
    sort(e+1, e+m+1);
    for(int i=1; i<=n; ++i) {
        ans[i].reset(), ans[i][i]=1;
    }
    for(int i=1; i<=m; ++i){
        for(int j=1; j<=n; ++j) {
            tr[j].clear();
            pat[j].reset();
            tag[j].clear();
        }
        U.clr();
        int lb=1, rb=i;
        while(e[lb].w*2<=e[i].w){
            while(e[rb].w+e[lb].w>e[i].w){
                U.merge(e[rb].x, e[rb].y, e[lb].w);
                --rb;
            }
            int x=e[lb].x, y=e[lb].y;
            x=U.gf(x); y=U.gf(y);
            if(x!=y){
                tag[x].push_back(make_pair(e[lb].w, U.cur[y]));
                tag[y].push_back(make_pair(e[lb].w, U.cur[x]));
                // cout<<"tag:"<<x<<' '<<y<<' '<<e[lb].w<<endl;
            }
            ++lb;
        }
        
        while(e[rb].w*2>e[i].w){
            U.merge(e[rb].x, e[rb].y, e[lb].w);
            --rb;
        }
        for(int j=1; j<=n; ++j) ans[j]|=U.cur[U.gf(j)];
        for(int j=1; j<=n; ++j) if(U.gf(j)==j){
            dfs(j);
        }
        for(int j=1; j<=n; ++j) ans[j]|=pat[j];
    }
    for(int i=1; i<=n; ++i){
        for(int j=1; j<=n; ++j) putchar(ans[i].test(j)?'1':'0');
        putchar('\n');
    }
}
int main(){
	// freopen("D:\\nya\\acm\\A\\test.in","r",stdin);
	// freopen("D:\\nya\\acm\\A\\test.out","w",stdout);
    int T;
    scanf("%d", &T);
    while(T--){
        solve();
    }
}