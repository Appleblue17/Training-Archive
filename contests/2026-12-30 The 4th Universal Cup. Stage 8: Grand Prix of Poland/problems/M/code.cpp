#include <bits/stdc++.h>
using namespace std;
const int N=4e5+5,INF=1e9;
int n,k;
int a[N],b[N];
double m[N];

double f[N],g[N];

signed main(){
    cin>>n>>k;
    for(int i=1;i<=n;i++) scanf("%d%d",&a[i],&b[i]),m[i]=1.0*(a[i]+b[i])/2;
    
    // k=0;
    for(int i=n-1;i>=1;i--){
        double l=a[i],r=b[i];
        double p=min(r,m[i+1]),q=min(l,m[i+1]);
        // cout<<p<<" "<<q<<" "<<l<<" "<<r<<endl;
        f[i]=f[i+1]+(m[i+1]*(p-q)-(p*p-q*q)/2)/(r-l);
        
        // cout<<f[i]<<endl;
    }
    cout<<f[1]<<endl;
}