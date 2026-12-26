#pragma GCC optimize(2)
#include<bits/stdc++.h>
using namespace std;
const int N=1005;
int n, m;
int a[N], b[N][N][2], lk[N][N][2], pre[N][N][2];
int _a[N];
#define ep emplace_back
void solve(){
    scanf("%d", &n);
    int sta=n+1;
    for(int i=1; i<=n; ++i) {
        scanf("%d", &a[i]);
        if(a[i]==1) sta=min(sta, i);
        _a[i]=-1;
    }
    for(int i=0; i<=n; ++i){
        for(int j=1; j<=n; ++j){
            b[i][j][0]=0; b[i][j][1]=0;
            lk[i][j][0]=0; lk[i][j][1]=0;
            pre[i][j][0]=0; pre[i][j][1]=0;
        }
    }
    b[0][0][0]=1;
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
                b[i][j][o]=1; lk[i][j][o]=0; pre[i][j][o]=o;
                for(int p=0; p<2; ++p) if(b[i-1][j-1][p]){
                    b[i][j][o^p]=1; lk[i][j][o^p]=1; pre[i][j][o^p]=o;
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
    for(int i=ans; i>=1; --i){
        vector<int> bd;
        
        bd.ep(n);
        
        for(int j=n; j>=1; --j){
            if(_a[j]!=-1) {
                if(pre[i][j][a[j]]==_a[j]){
                    if(!lk[i][j][a[j]]&&b[i-1][j][a[j]]){
                        _a[j]=a[j];
                        bd.ep(j); bd.ep(j-1);
                    }
                    else{
                        _a[j]=pre[i][j][a[j]];
                        _a[j-1]=a[j]^pre[i][j][a[j]];
                    }
                }
                else{
                    _a[j-1]=_a[j]^a[j];
                }
                continue;
            }
            
            if(!lk[i][j][a[j]]&&b[i-1][j][a[j]]){
                _a[j]=a[j];
                bd.ep(j); bd.ep(j-1);
            }
            else{
                _a[j]=pre[i][j][a[j]];
                _a[j-1]=a[j]^pre[i][j][a[j]];
            }
        }
        
        
        for(int j=1; j<=n; ++j){
            a[j]=_a[j]; _a[j]=-1;
            // cout<<a[j]<<' ';
        }
        // cout<<endl;
        
        bd.ep(1);
        printf("%d", (int)bd.size()/2);
        reverse(bd.begin(), bd.end());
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