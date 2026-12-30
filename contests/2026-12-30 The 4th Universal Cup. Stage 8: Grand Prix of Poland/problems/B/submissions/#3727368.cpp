#include <bits/stdc++.h>
using namespace std;
const int N=4e5+5,INF=1e9;
int n;
int a[N],b[N],mp[N];

signed main(){
    cin>>n;
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    
    int mx=0,pos;
    for(int i=1;i<=n;i++){
        if(a[i]>mx) mx=a[i],pos=i;
    }
    // cout<<pos<<endl;
    
    for(int i=1;i<=pos;i++) b[i]=a[i];
    sort(b+1,b+pos+1);    
    for(int i=1;i<=pos;i++) mp[a[i]]=i;
    
    int ans=0,cur=INF;
    for(int i=pos;i>=1;i--){
        int x=b[i];
        // cout<<mp[x]<<" ";
        if(mp[x]<cur) cur=mp[x],ans++;
        else break;
    }
    cout<<n-ans;
}