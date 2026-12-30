#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5,INF=1e9;
int n;

signed main(){
    cin>>n;
    int t=0;
    int mn=n,x=0,y=n;
    while(n%5==0){
        n/=5; t++;
        int val=t*2+n;
        if(val<mn && n-t*2>=0) x=t,y=n,mn=val;
    }
    // cout<<x<<" "<<y<<endl;
    for(int i=1;i<=x;i++) printf("AI");
    for(int i=1;i<=y-x*2;i++) printf("I");
}