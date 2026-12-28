#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+5,mod=1e9+7,inv2=(mod+1)/2;
int n;
char S[N];
int a[N];

int pw[N];
int f[N],g[N];

void gmod(int &x){
    x%=mod;
}

signed main(){
    scanf("%lld\n%s",&n,S+1);
    for(int i=1;i<=n;i++) a[i]=S[i]-'0';
    
    pw[0]=1;
    for(int i=1;i<=n;i++) pw[i]=pw[i-1]*3%mod;
    
    int ans=0;
    // gmod(g[n-1]+=pw[1]);
    // g[n]+=1;
    for(int i=n;i>=1;i--){
        gmod(g[i]+=(i==n)?1:pw[n-i-1]);
        
        // cout<<i<<": "<<f[i]<<" "<<g[i]<<endl;
        
        gmod(f[i-1]+=f[i]);
        gmod(g[i-1]+=f[i]);
        gmod(g[i-1]+=g[i]*10%mod);
        
        gmod(f[i-1]+=g[i]*a[i]%mod);
        gmod(g[i-1]+=g[i]*a[i]%mod);
        
        int val=1;
        // for(int j=0;j<=i-2;j++) gmod(val+=pw[j]);
        gmod(val+=(pw[i-1]+mod-1)%mod*inv2%mod);
        gmod(ans+=g[i]*a[i]%mod*val%mod);
        // cout<<g[i]*a[i]%mod*val%mod<<endl;
    }
    // cout<<0<<": "<<f[0]<<" "<<g[0]<<endl;
    // gmod(ans+=f[0]);
    
    cout<<ans;
}