#pragma GCC optimize(2)
#include<bits/stdc++.h>
using namespace std;
const int N=1005;
int n, m;
int a[N], b[N][N][2];
#define ep emplace_back
int tem[N][N];
void solve(){
    scanf("%d", &n);
    int sta=n+1;
    for(int i=1; i<=n; ++i) {
        scanf("%d", &a[i]);
        if(a[i]==1) sta=min(sta, i);
    }
    for(int i=0; i<=n; ++i){
        for(int j=1; j<=n; ++j){
            b[i][j][0]=0; b[i][j][1]=0;
            tem[j][i]=0;
        }
    }
    int stb=n+1;
    for(int i=1, x; i<=n; ++i) {
        scanf("%d", &x);
        b[0][i][x]=1;
        if(x) stb=min(stb, i);
    }
    // cout<<sta<<' '<<stb<<endl;
    if(sta!=stb){
        printf("-1\n");
        return ;
    }
    for(int i=1; i<=n; ++i){
        b[i][0][0]=1;
        for(int j=1; j<=n; ++j){
            for(int o=0; o<2; ++o) if(b[i-1][j][o]){
                b[i][j][o]=1; 
                for(int p=0; p<2; ++p) if(b[i-1][j-1][p]){
                    b[i][j][o^p]=1; 
                }
            }
        }
    }
    int ans=n+1;
    for(int i=0; i<=n; ++i){
        bool flg=1;
        for(int j=1; j<=n; ++j) flg&=b[i][j][a[j]];
        if(flg){
            ans=i; break;
        }
    }
    printf("%d\n", ans);
    for(int j=ans; j>=0; --j) tem[sta][j]=1;
    for(int i=sta+1; i<=n; ++i){
        tem[i][ans]=a[i];
        int lim=0;
        while(lim<=ans&&!tem[i-1][lim]) ++lim;
        for(int j=lim; j>=0; --j) tem[i][j]=b[0][i][1];
        bool flg=0;
        for(int j=ans-1; j>lim; --j){
            if(tem[i-1][j-1]==0&&!flg) tem[i][j]=a[i];
            else{
                flg=1;
                tem[i][j]=1;
            }
        }
    }
    for(int j=ans-1; j>=0; --j){
        vector<int> bd;
        for(int l=1; l<=n; ){
            if(tem[l][j+1]==tem[l][j]){
                ++l; continue;
            }
            int r=l;
            while(r+1<=n&&tem[r+1][j+1]!=tem[r+1][j]){
                ++r;
            }
            bd.ep(l-1); bd.ep(r);
            l=r+1;
        }
        printf("%d", (int)bd.size()/2);
        for(auto t:bd) printf(" %d", t);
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