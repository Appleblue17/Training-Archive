#include <bits/stdc++.h>
using namespace std;

const int N=1e3+10;
int n,m,ans[N*N*3],ps[N*N*3];
char s[N];
vector<int> g[N*N*3];

void add(int u,int v){
    g[u].push_back(v);
    g[v].push_back(u);
}

int f=0;
void dfs(int u,int fa){
    if(ps[u] != -1 && ps[u] != ans[u]){
        f=1;
    }
    for(int v:g[u]){
        if(v == fa)continue;
        ans[v] = 1-ans[u];
        
        dfs(v,u);
    }
}

void solve(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            int l=i*N+j-1,r=i*N+j,u=(i-1)*N+j+N*N,d=i*N+j+N*N;
            g[l].clear();g[r].clear();g[u].clear();g[d].clear();
            ps[l]=ps[r]=ps[d]=ps[u]=-1;ans[l]=ans[r]=ans[d]=ans[u]=-1;
        }
    }
    cout << n << endl;
    for(int i=1;i<=n;i++){
        scanf("%s",s+1);
        for(int j=1;j<=m;j++){
            int l=i*N+j-1,r=i*N+j,u=(i-1)*N+j+N*N,d=i*N+j+N*N;
            if(s[j] == '0'){
                ps[l]=ps[r]=ps[d]=ps[u]=0;
            }
            else if(s[j] == '1'){
                add(l,u);add(u,r);add(r,d);add(d,l);
            }
            else if(s[j] == '2'){
                add(l,r);add(u,d);
            }
            else if(s[j] == '3'){
                ps[l]=ps[d]=0;
                add(r,u);
            }
            else if(s[j] == '4'){
                ps[l]=ps[r]=0;
                add(u,d);
            }
            else if(s[j] == '5'){
                ps[r]=ps[d]=0;
                add(l,u);
            }
            else if(s[j] == '6'){
                ps[l]=ps[u]=0;
                add(r,d);
            }
            else if(s[j] == '7'){
                ps[u]=ps[d]=0;
                add(l,r);
            }
            else if(s[j] == '8'){
                ps[r]=ps[u]=0;
                add(l,d);
            }
            else if(s[j] == '9'){
                ps[l]=ps[r]=ps[d]=ps[u]=1;
            }
            else if(s[j] == 'A'){
                ps[l]=ps[r]=1;
                add(u,d);
            }
            else if(s[j] == 'B'){
                ps[u]=ps[d]=1;
                add(l,r);
            }
        }
    }
    
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            int t[4];
            t[0]=i*N+j-1,t[1]=i*N+j,t[2]=(i-1)*N+j+N*N,t[3]=i*N+j+N*N;
            for(int k=0;k<=3;k++){
                int l = t[k];
                if(ans[l] == -1){
                    ans[l] = 1;f=0;
                    dfs(l,0);
                    if(f){
                        ans[l]=0;
                        dfs(l,0);
                    }
                }
            }
            
        }
    }
    
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            int l=i*N+j-1,r=i*N+j,u=(i-1)*N+j+N*N,d=i*N+j+N*N;
            if(ans[r]){
                printf("o-");
            }
            else{
                printf("o.");
            }
        }
        printf("\n");
        for(int j=1;j<=m;j++){
            int l=i*N+j-1,r=i*N+j,u=(i-1)*N+j+N*N,d=i*N+j+N*N;
            if(ans[d]){
                printf("|.");
            }
            else{
                printf("..");
            }
        }
        printf("\n");
    }
    cout << '^' << endl;
}

int main(){
    
    int T;cin>>T;
    while(T--){
        solve();
    }
    cout << '^' << endl;
}