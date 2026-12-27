#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e6+5,M=1e6,mod=1048573;
char typ[10];
int n,k;
int a[N];


void gmod(int &x){
    x%=mod;
}
int ksm(int a,int x){
    int tot=1;
    while(x){
        if(x & 1) tot=tot*a%mod;
        a=a*a%mod;
        x>>=1;
    }
    return tot;
}


namespace Alice{
    
    void solve(){
        for(int i=1;i<=n+k;i++) scanf("%lld",&a[i]);
        for(int t=1;t<=k;t++){
            int tot=0;
            for(int i=1;i<=n+k;i++) gmod(tot+=ksm(a[i],t));
            printf("%lld ",tot);
        }
        printf("\n");
    }
}

namespace Bob{
    int b[N];
    int F[N],G[N];
    
    void solve(){
        for(int i=1;i<=k;i++) scanf("%lld",&b[i]);
        for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
        
        for(int t=1;t<=k;t++){
            int tot=0;
            for(int i=1;i<=n;i++) gmod(tot+=ksm(a[i],t));
            gmod(b[t]+=mod-tot);
        }
        // for(int i=0;i<=k;i++) cout<<b[i]<<" "; cout<<endl;
        
        for(int i=1;i<=k;i++) F[i]=mod-b[i]*ksm(i,mod-2)%mod;
        
        // for(int i=0;i<=k;i++) cout<<F[i]<<" "; cout<<endl;
        
        G[0]=1;
        for(int i=0;i<k;i++){
            int tot=0;
            for(int j=0;j<=i;j++) gmod(tot+=(j+1)*F[j+1]%mod*G[i-j]%mod);
            G[i+1]=tot*ksm(i+1,mod-2)%mod;
        }
        
        // for(int i=0;i<=k;i++) cout<<G[i]<<" "; cout<<endl;
        
        for(int i=1;i<=M;i++){
            int x=ksm(i,mod-2),tot=0,s=1;
            for(int t=0;t<=k;t++) gmod(tot+=G[t]*s%mod),s=s*x%mod;
            if(!tot) printf("%lld ",i);
        }
        printf("\n");
    }
    
}

signed main(){
    scanf("%s %lld %lld",typ,&n,&k);
    if(typ[0]=='f') Alice::solve();
    else Bob::solve();
}