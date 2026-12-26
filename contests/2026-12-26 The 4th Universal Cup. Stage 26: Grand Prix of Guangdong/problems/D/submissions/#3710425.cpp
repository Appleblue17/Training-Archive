#include<bits/stdc++.h>
using namespace std;
const int N = 210000;
const int inf=1e9+5;
int n;
int p[N];
bool del[N];
int pos[N], repos[N];
struct mat{
    int a[2][2];
    mat(){
        a[0][0]=a[0][1]=a[1][0]=a[1][1]=inf;
    }
};
inline mat operator *(mat x, mat y){
    mat z;
    for(int k=0; k<2; ++k){
        for(int i=0; i<2; ++i){
            for(int j=0; j<2; ++j){
                z.a[i][j]=min(z.a[i][j], x.a[i][k]+y.a[k][j]);
            }
        }
    }
    return z;
}
int pre[N], suf[N];
mat tr[N<<2];
void clr(int p, int l, int r){
    if(l==r){
        tr[p].a[0][0]=0; tr[p].a[0][1]=1;
        tr[p].a[1][0]=0; tr[p].a[1][1]=1;
        return ;
    }
    int mid=(l+r)>>1;
    clr(p<<1, l, mid); clr(p<<1|1, mid+1, r);
    tr[p]=tr[p<<1]*tr[p<<1|1];
}
mat get(int p, int l, int r, int L, int R){
    if(L<=l&&r<=R){
        return tr[p];
    }
    int mid=(l+r)>>1;
    if(L<=mid&&R>mid) return get(p<<1, l, mid, L, R)*get(p<<1|1, mid+1, r, L, R);
    if(L<=mid) return get(p<<1, l, mid, L, R);
    return get(p<<1|1, mid+1, r, L, R);
}
void mdf(int p, int l, int r, int x, mat v){
    if(l==r){
        tr[p]=v;
        return ;
    }
    int mid=(l+r)>>1;
    if(x<=mid) mdf(p<<1, l, mid, x, v);
    else mdf(p<<1|1, mid+1, r, x, v);
    tr[p]=tr[p<<1]*tr[p<<1|1];
}
void solve(){
    scanf("%d", &n);
    for(int i=1; i<=n; ++i) del[i]=0;
    for(int i=1; i<=n-3; ++i){
        scanf("%d", &p[i]);
        del[p[i]]=1;
    }
    int st=1;
    while(del[st]) ++st;
    for(int i=1; i<=n; ++i) pre[i]=i-1, suf[i]=i+1;
    pre[1]=n; suf[n]=1;
    for(int i=1; i<=n; ++i){
        ++st; if(st>n) st-=n;
        pos[i]=st; repos[st]=i;
    }
    // cout<<"st:"<<st<<endl;
    // repos[st]=0;
    clr(1, 1, n);
    for(int i=1; i<=n-3; ++i){
        int w=p[i];
        int u=pre[w], v=suf[w];
        pre[v]=u; suf[u]=v;
        int l=repos[u], r=repos[v];
        if(l==n) l=0;
        mat cur=get(1, 1, n, l+1, r);
        cur.a[0][0]=inf;
        mat zero; zero.a[0][0]=0; zero.a[1][1]=0;
        mdf(1, 1, n, repos[w], zero);
        mdf(1, 1, n, repos[v], cur);
        
        zero=zero*tr[1];
        printf("%d ", min(zero.a[0][0], zero.a[1][1]));
    }
    putchar('\n');
    // cout<<endl;
}

int main(){
    int T;
    scanf("%d", &T);
    while(T--){
        solve();
    }
}