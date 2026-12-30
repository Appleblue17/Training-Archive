#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=4e5+5,mod=1e9+7,inv2=(mod+1)/2;
int n,m,ans;


int ksm(int a,int x){
    int tot=1;
    while(x){
        if(x & 1) tot=tot*a%mod;
        a=a*a%mod;
        x>>=1;
    }
    return tot;
}
int mul[N];
void init(int lim){
    mul[0]=1;
    for(int i=1;i<=lim;i++) mul[i]=mul[i-1]*i%mod;
}

int F[N];


void gmod(int &x){
    x%=mod;
}
int dp[N],f[N],g[N];

void upd(int *f,int v){
    for(int i=v;i<=n;i++) gmod(f[i]+=f[i-v]);
}

signed main(){
    init(N-5);
    
    cin>>n;
    F[1]=F[2]=1;
    int m=1;
    while(m<n && F[m+1]<=n){
        m++;
        F[m+1]=F[m-1]+F[m];
    }
    // cout<<"m="<<m<<endl;
    
    int ans=0;
    // n=1
    gmod(ans+=n);
    // n=2
    gmod(ans+=n*n%mod);
    
    int alc=0;
    for(int i=1;i<=n;i++) gmod(alc+=ksm(n,i));
    
    dp[0]=1;
    for(int t=3;t<=m;t++){
        // cout<<"--- start "<<t<<endl;
        upd(dp,F[t-2]);
        
        for(int i=0;i<=n;i++) f[i]=dp[i];
        int r=n-F[t];
        
        upd(f,F[t]);
        int tot=0;
        for(int i=0;i<=r;i++) gmod(tot+=f[i]);
        // cout<<tot<<" ";
        gmod(ans+=tot*mul[t]%mod*inv2%mod);
        
        upd(f,F[t-1]);
        tot=0;
        for(int i=0;i<=r-F[t-1];i++) gmod(tot+=f[i]);
        // cout<<tot<<endl;
        gmod(ans+=tot*mul[t]%mod);
    }
    // cout<<alc<<" "<<ans<<endl;
    cout<<(alc+mod-ans)%mod;
}