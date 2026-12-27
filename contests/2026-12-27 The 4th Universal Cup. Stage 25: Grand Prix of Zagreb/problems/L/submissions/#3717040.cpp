#include <bits/stdc++.h>
using namespace std;

const int N=1e3+10;
int n,m,ans[N*N*4],ps[N*N*4],vis[N*N*4];
char s[N][N];
vector<int> g[N*N*4];

void add(int u,int v){
    g[u].push_back(v);
    g[v].push_back(u);
}

int f=0;
void dfs(int u,int fa,int vf){
    if(ps[u] != -1 && ps[u] != ans[u]){
        f=1;
    }
    for(int v:g[u]){
        if(v == fa)continue;
        if(vis[v] != vf)continue;
        vis[v] = 1-vf;
        ans[v] = 1-ans[u];
        
        dfs(v,u,vf);
    }
}

void solve(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            int l=i*N+j-1,r=i*N+j,u=(i-1)*N+j+N*N,d=i*N+j+N*N;
            g[l].clear();g[r].clear();g[u].clear();g[d].clear();
            ps[l]=ps[r]=ps[d]=ps[u]=-1;ans[l]=ans[r]=ans[d]=ans[u]=-1;vis[l]=vis[r]=vis[d]=vis[u]=0;
        }
    }
    //cout << n << endl;
    for(int i=1;i<=n;i++){
        scanf("%s",s[i]+1);
        for(int j=1;j<=m;j++){
            int l=i*N+j-1,r=i*N+j,u=(i-1)*N+j+N*N,d=i*N+j+N*N;
            if(s[i][j] == '0'){
                ps[l]=ps[r]=ps[d]=ps[u]=0;
            }
            else if(s[i][j] == '1'){
                add(l,u);add(u,r);add(r,d);add(d,l);
            }
            else if(s[i][j] == '2'){
                add(l,r);add(u,d);
            }
            else if(s[i][j] == '3'){
                ps[l]=ps[d]=0;
                add(r,u);
            }
            else if(s[i][j] == '4'){
                ps[l]=ps[r]=0;
                add(u,d);
            }
            else if(s[i][j] == '5'){
                ps[r]=ps[d]=0;
                add(l,u);
            }
            else if(s[i][j] == '6'){
                ps[l]=ps[u]=0;
                add(r,d);
            }
            else if(s[i][j] == '7'){
                ps[u]=ps[d]=0;
                add(l,r);
            }
            else if(s[i][j] == '8'){
                ps[r]=ps[u]=0;
                add(l,d);
            }
            else if(s[i][j] == '9'){
                ps[l]=ps[r]=ps[d]=ps[u]=1;
            }
            else if(s[i][j] == 'A'){
                ps[l]=ps[r]=1;
                add(u,d);
            }
            else if(s[i][j] == 'B'){
                ps[u]=ps[d]=1;
                add(l,r);
            }
            
            if(i == 1)ps[u]=0;
            if(j == 1)ps[l]=0;
            if(i == n)ps[d]=0;
            if(j == m)ps[r]=0;
        }
    }
    
    for(int i=1;i<=n;i++){
        //cout << i << endl;
        for(int j=1;j<=m;j++){
            int t[4];
            t[0]=i*N+j-1,t[1]=i*N+j,t[2]=(i-1)*N+j+N*N,t[3]=i*N+j+N*N;
            for(int k=0;k<=3;k++){
                int l = t[k];
                if(ans[l] == -1){
                    ans[l] = 1;f=0;
                    dfs(l,0,0);
                    if(f){
                        ans[l]=0;
                        dfs(l,0,1);
                    }
                }
            }
            
        }
    }
    
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            int l=i*N+j-1,r=i*N+j,u=(i-1)*N+j+N*N,d=i*N+j+N*N;
            
            if(s[i][j] != '0'){
                printf("o");
            }
            else{
                printf(".");
            }
            
            if(j == m)continue;
            
            if(ans[r]){
                printf("-");
            }
            else{
                printf(".");
            }
        }
        printf("\n");
        if(i == n)continue;
        for(int j=1;j<=m;j++){
            int l=i*N+j-1,r=i*N+j,u=(i-1)*N+j+N*N,d=i*N+j+N*N;
            if(ans[d]){
                printf("|");
            }
            else{
                printf(".");
            }
            if(j == m)continue;
            printf(".");
        }
        printf("\n");
    }
}

int main(){
    
    int T;cin>>T;
    while(T--){
        solve();
    }
}