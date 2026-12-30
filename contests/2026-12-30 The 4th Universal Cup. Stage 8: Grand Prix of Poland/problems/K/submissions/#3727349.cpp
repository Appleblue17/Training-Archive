#include <bits/stdc++.h>
using namespace std;
const int N=1e6+10,INF=1e9;
int n,a[N],l[N],r[N],ans;

signed main(){
    ans = 1e9;
    cin>>n;
    for(int i=1;i<=n;i++){
        scanf("%d",&a[i]);
    }
    l[1]=a[1];r[n]=a[n];
    for(int i=2;i<=n;i++){
        l[i]=max(l[i-1],a[i]);
    }
    for(int i=n-1;i>=1;i--){
        r[i]=max(r[i+1],a[i]);
    }
    for(int i=1;i<n;i++){
        ans = min(ans,abs(l[i]-r[i+1]));
    }
    printf("%d\n",ans);
}