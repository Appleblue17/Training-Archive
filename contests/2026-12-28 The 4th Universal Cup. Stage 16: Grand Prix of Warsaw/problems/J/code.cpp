#include <bits/stdc++.h>
using namespace std;
// #define int long long
#define pii pair<int,int>
const int K=22,M=3e6+5;
int n,k,m;

vector <pii> V[K];

int v[M],vid;

int c[M];
int f[M];

struct poly{
    int A,B,C; // A+Bx+Cx^2
    void pr(){
        printf("%d+%dx+%dx^2 ",A,B,C);
    }
};
poly operator +(poly X,poly Y){
    return (poly){X.A+Y.A,X.B+Y.B,X.C+Y.C};
}
poly timesX(poly X){
    return (poly){
        0,
        X.A,
        X.B+X.C};
}


poly F[M];
void FWTand(poly *f,int n){
    for(int l=1;l<n;l<<=1){
        for(int i=0;i<n;i+=l*2){
            for(int j=0;j<l;j++){
                int x=i+j,y=i+j+l;
                poly X=f[x],Y=f[y];
                f[x]=X+Y;
                f[y]=X+timesX(Y);
            }
        }
    }
}

signed main(){
    scanf("%d%d%d",&n,&k,&m);
    
    for(int i=0;i<k;i++){
        int cnt; scanf("%d",&cnt);
        for(int j=1;j<=cnt;j++){
            int l,r; scanf("%d%d",&l,&r);
            V[i].push_back({l,r});
            v[++vid]=l,v[++vid]=r+1;
        }
    }
    v[++vid]=1,v[++vid]=n+1;
    sort(v+1,v+vid+1);
    vid=unique(v+1,v+vid+1)-v-1;
    
    for(int i=0;i<k;i++){
        for(pii e: V[i]){
            int l=e.first,r=e.second+1;
            l=lower_bound(v+1,v+vid+1,l)-v;
            r=lower_bound(v+1,v+vid+1,r)-v;
            
            c[l]^=(1<<i);
            c[r]^=(1<<i);
        }
    }
    for(int i=1;i<=vid;i++) c[i]^=c[i-1];
    // for(int i=1;i<=vid;i++) cout<<v[i]<<" "<<c[i]<<endl;
    
    for(int i=1;i<vid;i++){
        f[c[i]]+=v[i+1]-v[i];
    }
    // cout<<endl;
    
    // for(int i=0;i<(1<<k);i++) cout<<f[i]<<" "; cout<<endl;
    for(int i=0;i<(1<<k);i++) F[i]={f[i],0,0};
    FWTand(F,1<<k);
    // for(int i=0;i<(1<<k);i++) cout<<F[i].C<<" ";
    int tot=0;
    for(int i=0;i<(1<<k);i++) tot+=(F[i].C>=m);
    cout<<tot;
}