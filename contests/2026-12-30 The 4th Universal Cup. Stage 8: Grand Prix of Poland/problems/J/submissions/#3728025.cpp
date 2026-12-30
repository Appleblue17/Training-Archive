#include <bits/stdc++.h>
using namespace std;
const int N=2005;
int n, lim[4];
int a[N][N];
int lp[4][N][N], rp[4][N][N];
int sum[N][N];
void solve(){
    scanf("%d", &n);
    for(int i=0; i<4; ++i) scanf("%d", &lim[i]);
    for(int i=0; i<=n+1; ++i){
        for(int j=0; j<=n+1; ++j){
            for(int o=0; o<4; ++o){
                lp[o][i][j]=0; rp[o][i][j]=0;
            }
        }
    }
    for(int i=1; i<=n; ++i){
        for(int j=1; j<=n; ++j){
            scanf("%d", &a[i][j]);
            sum[i][j]=a[i][j]+sum[i][j-1]+sum[i-1][j]-sum[i-1][j-1];
        }
    }
    for(int i=1; i<=n; ++i){
        for(int j=1; j<=n; ++j){
            lp[0][i][j]=min(lp[0][i][j-1]-a[i][j], lp[0][i-1][j]+a[i][j]);
            rp[0][i][j]=max(rp[0][i][j-1]-a[i][j], rp[0][i-1][j]+a[i][j]);
        }
    }
    
    for(int i=1; i<=n; ++i){
        for(int j=n; j>=1; --j){
            lp[1][i][j]=min(lp[1][i][j+1]+a[i][j], lp[1][i-1][j]-a[i][j]);
            rp[1][i][j]=max(rp[1][i][j+1]+a[i][j], rp[1][i-1][j]-a[i][j]);
        }
    }
    
    for(int i=n; i>=1; --i){
        for(int j=1; j<=n; ++j){
            lp[2][i][j]=min(lp[2][i][j-1]+a[i][j], lp[2][i+1][j]-a[i][j]);
            rp[2][i][j]=max(rp[2][i][j-1]+a[i][j], rp[2][i+1][j]-a[i][j]);
        }
    }
    
    for(int i=n; i>=1; --i){
        for(int j=n; j>=1; --j){
            lp[3][i][j]=min(lp[3][i][j+1]-a[i][j], lp[3][i+1][j]+a[i][j]);
            rp[3][i][j]=max(rp[3][i][j+1]-a[i][j], rp[3][i+1][j]+a[i][j]);
        }
    }
    
    for(int i=0; i<=n; ++i){
        for(int j=0; j<=n; ++j){
            int x=sum[i][j], w=sum[i][n]-sum[i][j], y=sum[n][j]-sum[i][j], z=sum[n][n]-x-w-y;
            int la=lp[0][i][j], ra=rp[0][i][j];
            int ld=lp[1][i][j], rd=rp[1][i][j];
            int lb=lp[2][i][j], rb=rp[2][i][j];
            int lc=lp[3][i][j], rc=rp[3][i][j];
            {
                int mx=ra-lb, mn=la-rb;
                int val=2*
            }
        }
    }
}
signed main(){
    int T; scanf("%d", &T);
    while(T--){
        solve();
    }
}