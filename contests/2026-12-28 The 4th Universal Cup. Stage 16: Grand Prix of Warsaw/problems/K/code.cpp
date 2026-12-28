#include <bits/stdc++.h>
using namespace std;
// #define int long long
const int N=2e5+5;
const double INF=1e18;
int T,n;
int a[N];
double m[N],v[N];

struct abc{
    double m,v;
}p[N],q[N];
bool cmpm(abc X,abc Y){
    return X.m<Y.m;
}
bool cmpv(abc X,abc Y){
    return X.v<Y.v;
}

double cal(abc X,abc Y,double M){
    // double M=(X.m-Y.m)*(X.m-Y.m);
    return M/4+(X.v+Y.v)/2+(X.v-Y.v)*(X.v-Y.v)/(M*4);
}

signed main(){
    cin>>T;
    while(T--){
        scanf("%d",&n);
        double mn=INF,mx=-INF;
        for(int i=1;i<=n;i++){
            int c; scanf("%d",&c);
            double s=0,ss=0;
            for(int j=1;j<=c;j++){
                int x; scanf("%d",&x);
                s+=x;
                ss+=1.0*x*x;
            }
            m[i]=s/c,v[i]=ss/c-m[i]*m[i];
            mn=min(mn,v[i]),mx=max(mx,v[i]);
            p[i]=q[i]={m[i],v[i]};
        }
        
        sort(p+1,p+n+1,cmpv);
        sort(q+1,q+n+1,cmpm);
        
        // for(int i=1;i<=n;i++){
        //     for(int j=i+1;j<=n;j++){
        //         abc x=p[i],y=p[j];
        //         double M=(x.m-y.m)*(x.m-y.m);
        //         if(abs(x.v-y.v)<M) mx=max(mx,cal(x,y,M));
        //     }
        // }
        for(int i=n;i>=1;i--){
            int h=1,t=n;
            abc x=p[i];
            int num=0;
            while(h<=t && num<=20000){
                abc y;
                if(abs(p[i].m-q[h].m)>abs(p[i].m-q[t].m)){
                    y=q[h]; h++;
                }
                else{
                    y=q[t]; t--;
                }
                
                double M=(x.m-y.m)*(x.m-y.m);
                if(x.v+M/4<mx) break;
                if(abs(x.v-y.v)<M) mx=max(mx,cal(x,y,M));
                num++;
            }
        }
        
        printf("%.12lf %.12lf\n",mn,mx);
    }
}