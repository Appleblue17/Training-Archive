#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e6+5;
const ll inf=1e18;
int n, m;
ll w[N]; int s[N];
ll sum[N];
int tim[N];
int ql[N], qr[N];
ll ans[N];
vector<int> qry[N];
int main(){
	// freopen("D:\\nya\\acm\\A\\test.in","r",stdin);
	// freopen("D:\\nya\\acm\\A\\test.out","w",stdout);
    scanf("%d", &n);
    for(int i=1; i<=n; ++i){
        scanf("%lld", &w[i]);
        char c=getchar();
        while(c!='R'&&c!='L'){
            c=getchar();
        }
        s[i]=c=='R';
        sum[i]=sum[i-1]+w[i];
    }
    w[n+1]=inf;
    vector<int> item;
    tim[n+1]=n+1;
    item.push_back(n+1);
    for(int i=n; i>=1; --i){
        tim[i]=i+1;
        if(s[i]==0) {
            continue;
        }
        ll cur=w[i];
        while(true){
            if(cur>=w[tim[i]]){
                cur+=w[tim[i]];
                w[tim[i]]=0;
                tim[i]=tim[tim[i]];
            }
            else{
                w[i]=0;
                w[tim[i]]+=cur;
                break;
            }
        }
        item.push_back(i);
    }
    sort(item.begin(), item.end(), [&](int x, int y){return tim[x]<tim[y];});
    // for(auto t:item){
    //     cout<<t<<' '<<tim[t]<<endl;
    // }
    // exit(0);
    scanf("%d", &m);
    for(int i=1; i<=m; ++i){
        scanf("%d%d", &ql[i], &qr[i]);
        qry[qr[i]].push_back(i);
    }
    set<int> bin;
    for(int i=n; i>=1; --i){
        while(!item.empty()&&tim[item.back()]>i){
            bin.insert(item.back());
            item.pop_back();
        }
        for(auto id:qry[i]){
            int pos=min(i+1, *bin.lower_bound(ql[id]));
            // cout<<id<<' '<<pos<<endl;
            ans[id]=sum[i]-sum[pos-1];
        }
    }
    for(int i=1; i<=m; ++i){
        printf("%lld %lld\n", sum[qr[i]]-sum[ql[i]-1]-ans[i], ans[i]);
    }
}