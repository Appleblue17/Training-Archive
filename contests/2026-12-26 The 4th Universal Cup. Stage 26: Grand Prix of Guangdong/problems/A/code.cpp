#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
int T,n,m;
vector <int> G[N];

int a[N],col[N];

int fa[N],siz[N];
int getf(int x){
    if(x==fa[x]) return x;
    return fa[x]=getf(fa[x]);
}
void merge(int x,int y){
    // cout<<"merge "<<x<<" "<<y<<endl;
    x=getf(x),y=getf(y);
    if(x!=y){
        fa[y]=x;
        siz[x]+=siz[y];
    }
}

void dfs(int u,int fa){
    for(int v: G[u]){
        if(v==fa) continue;
        dfs(v,u);
    }
    if(!fa) return ;
    if(!col[u]) merge(fa,u);
    else if(siz[u]<=1 && !col[fa]){
        // cout<<" sp "<<u<<" "<<fa<<endl;
        merge(fa,u);
        col[fa]=col[u];
    }
}

int ans[N];


int main(){
    scanf("%d", &T);
    while(T--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) fa[i]=i,siz[i]=1,col[i]=0,G[i].clear();
        for(int i=1;i<=m;i++) scanf("%d",&a[i]),col[a[i]]=i;
        
        for(int i=1;i<n;i++){
            int u,v; scanf("%d%d",&u,&v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        
        if(n==1){
            printf("YES\n1\n");
            continue;
        }
        
        int rt=a[1];
        dfs(rt,0);
        
        bool fl=1;
        for(int i=1;i<=n && fl;i++){
            int x=getf(i);
            if(siz[x]<=1) fl=0;
            else ans[i]=col[x];
        }
        
        if(!fl) printf("NO\n");
        else{
            printf("YES\n");
            for(int i=1;i<=n;i++) printf("%d ",ans[i]);
            printf("\n");
        }
    }
}