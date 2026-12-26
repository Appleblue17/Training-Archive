#include<bits/stdc++.h>
using namespace std;
#define int long long
int T,p,q;

signed main(){
    cin>>T;
    while(T--){
        scanf("%lld%lld",&p,&q);
        bool fl=0;
        if(p<q) swap(p,q),fl=1;
        
        int A=1,B=1;
        while(p>=2*q){
            if(p>=2*q*27){ // p>=(q*27)*2
                q*=27; A*=3;
            }
            else if(p>=2*q*8){ // p>=(q*8)*2
                q*=8; A*=2;
            }
            else if(p>q*4){ // p>(q*8)/2
                q*=8,A*=2;
                break;
            }
            else{
                while(p>=2*q){
                    p*=8,B*=2;
                    q*=27,A*=3;
                }
                break;
            }
        }
        
        // cout<<p<<" "<<q<<" | "<<A<<" "<<B<<endl;
        int x=3*p,z=3*q,y=2*q-p,w=2*p-q;
        int a=x+y,b=x-y,c=z+w,d=z-w;
        a*=A,b*=A,c*=B,d*=B;
        // cout<<1.0*(a*a*a+b*b*b)/(c*c*c+d*d*d)<<endl;
        if(!fl) printf("%lld %lld %lld %lld\n",a,b,c,d);
        else printf("%lld %lld %lld %lld\n",c,d,a,b);
    }
    
}