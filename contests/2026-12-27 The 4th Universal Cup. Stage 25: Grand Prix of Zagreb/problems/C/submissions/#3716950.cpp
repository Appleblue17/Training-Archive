#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N=1e6+5,M=3e5;
int T,n,m;
unordered_map <ll,int> mp;
vector <int> G[N];

ll ID(int x,int y){
    return 1ll*x*M+y;
}

int id(ll u){
    if(!mp[u]) mp[u]=++m;
    return mp[u];
}

void add(int u,int v){
    G[u].push_back(v);
}


bool FL;


int dep[N];
bool vis[N],ins[N];

void dfs(int u){
    vis[u]=1;
    ins[u]=1;
    
    // cout<<u<<" = "<<dep[u]<<endl;
    for(int v: G[u]){
        // cout<<"  look "<<u<<" "<<v<<"  |  "<<dep[u]<<" "<<dep[v]<<endl;
        if(!vis[v]){
            dep[v]=dep[u]+1;
            dfs(v);
        }
        else if(ins[v] && (dep[u]-dep[v]+1)%3){
            FL=1;
        }
    }
    ins[u]=0;
}

int main(){
    cin>>T;
    while(T--){
        scanf("%d",&n);
        m=0;
        mp.clear();
        FL=0;
        
        for(int i=1;i<=n;i++){
            int a,b,c; scanf("%d%d%d",&a,&b,&c);
            int x=id(ID(a,b)),y=id(ID(b,c)),z=id(ID(c,a));
            int xx=id(ID(a,c)),yy=id(ID(c,b)),zz=id(ID(b,a));
            add(x,y),add(y,z),add(z,x);
            add(xx,yy),add(yy,zz),add(zz,xx);
            
            // cout<<"  => "<<x<<" "<<y<<" "<<z<<endl;
            // cout<<"  => "<<xx<<" "<<yy<<" "<<zz<<endl;
            // cout<<"  "<<a<<"+"<<b<<"="<<x<<endl;
            // cout<<"  "<<b<<"+"<<c<<"="<<y<<endl;
            // cout<<"  "<<a<<"+"<<c<<"="<<z<<endl;
        }
        
        for(int u=1;u<=m;u++){
            if(vis[u]) continue;
            dep[u]=0;
            dfs(u);
        }
        
        if(FL) printf("yes\n");
        else printf("no\n");
        
        for(int i=1;i<=m;i++) G[i].clear(),dep[i]=0,vis[i]=0;
    }
}