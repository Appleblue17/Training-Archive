#include <bits/stdc++.h>
using namespace std;
const int N=1e6+5,INF=1e9;
int T,n;
int a[N];

int sL[N],sR[N];
int L[N],R[N],p[N];

void upd(){
    for(int i=1;i<=n;i++) L[i]=max(L[i],L[i-1]-1),R[i]=min(R[i],R[i-1]+1);
    for(int i=n-1;i>=0;i--) L[i]=max(L[i],L[i+1]-1),R[i]=min(R[i],R[i+1]+1);
}

int main(){
    cin>>T;
    while(T--){
        scanf("%d",&n);
        for(int i=0;i<=n;i++) L[i]=0,R[i]=INF;
        
        for(int i=1;i<n;i++){
            scanf("%d",&a[i]);
            if(a[i]>0) L[i]=a[i];
            else R[i]=n-(-a[i]);
        }
        
        while(L[0]+R[n]!=n || L[n]+R[0]!=n){
            R[n]=min(R[n],n-L[0]);
            R[0]=min(R[0],n-L[n]);
            L[n]=max(L[n],n-R[0]);
            L[0]=max(L[0],n-R[n]);
            upd();
        }
        
        // for(int i=0;i<=n;i++) cout<<L[i]<<" "; cout<<endl;
        // for(int i=0;i<=n;i++) cout<<R[i]<<" "; cout<<endl;
        
        for(int i=0;i<=n;i++) sL[i]=L[i],sR[i]=R[i];
        
        for(int x=sL[0];x<=min(sR[0],sL[0]+1);x++){
            for(int i=0;i<=n;i++) L[i]=sL[i],R[i]=sR[i];
            L[0]=R[0]=x; L[n]=R[n]=n-x;
            upd();
            bool fl=1;
            for(int i=1;i<=n && fl;i++){
                if(L[i]>R[i]) fl=0;
            }
            if(fl){
                // cout<<"OK"<<endl;
                break;
            }
        }
        
        // for(int i=0;i<=n;i++) cout<<L[i]<<" "; cout<<endl;
        // for(int i=0;i<=n;i++) cout<<R[i]<<" "; cout<<endl;
        
        
        p[0]=L[0];
        for(int i=1;i<=n;i++){
            for(int t=-1;t<=1;t+=2){
                int x=p[i-1]+t;
                if(x>=L[i] && x<=R[i]){
                    p[i]=x;
                    break;
                }
            }
        }
        // for(int i=0;i<=n;i++) cout<<p[i]<<" "; cout<<endl;
        
        for(int i=1;i<=n;i++){
            if(p[i]>p[i-1]) putchar('>');
            else putchar('<');
        }
        putchar('\n');
        // cout<<endl;
    }
}