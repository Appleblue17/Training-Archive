#include <bits/stdc++.h>
using namespace std;
const int N=25,M=(1<<24)+100,mod=998244353;
int n,m;

void gmod(int &x){
    x+=(x>>31 & mod);
}

int dp[2][M],id;

int main(){
    cin>>n>>m;
    
    dp[id][0]=1;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            for(int mac=0;mac<(1<<m);mac++) dp[id^1][mac]=0;
            for(int mac=0;mac<(1<<m);mac++){
                int val=dp[id][mac];
                if(!val) continue;
                
                for(int x=0;x<=1;x++){
                    if(x){
                        if(mac & 1) continue;
                        if(j>1 && (mac>>(m-1) & 1)) continue;
                    }
                    
                    int nmac=(mac>>1) | (x<<(m-1));
                    gmod(dp[id^1][nmac]+=val-mod);
                }
            }
            id^=1;
            
            // cout<<i<<" "<<j<<": ";
            // for(int mac=0;mac<(1<<m);mac++) cout<<dp[id][mac]<<" ";
            // cout<<endl;
        }
    }
    
    int tot=0;
    for(int mac=0;mac<(1<<m);mac++) gmod(tot+=dp[id][mac]-mod);
    cout<<tot*2%mod<<endl;
}