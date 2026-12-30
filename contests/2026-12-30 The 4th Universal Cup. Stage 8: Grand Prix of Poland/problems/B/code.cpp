#include <bits/stdc++.h>
using namespace std;
const int N=4e5+5,INF=1e9;
int n,ans;
int a[N],mp[N];
bool vis[N];

signed main(){
    cin>>n;
    for(int i=1;i<=n;i++) scanf("%d",&a[i]),mp[a[i]]=i;
    reverse(mp+1,mp+n+1);
    
    // for(int i=1;i<=n;i++) cout<<mp[i]<<" "; cout<<endl;
    
    int cur=INF,h=1,num=0;
    for(int i=1;i<=n;i++){
        if(cur<mp[i]){
            while(h<=i){
                while(!vis[h]) h++;
                if(mp[h]<mp[i]) break;
                vis[h]=0; h++; num--;
            }
        }
        else{
            cur=mp[i];
            vis[i]=1; num++;
        }
        ans=max(ans,num);
    }
    cout<<n-ans;
}