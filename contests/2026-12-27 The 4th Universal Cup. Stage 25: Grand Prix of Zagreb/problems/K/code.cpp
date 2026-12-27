#include <bits/stdc++.h>
using namespace std;
#define pii pair<int,int>
const int N=6e5+5,INF=1e9;
int T,n,m,a[N];


priority_queue <pii> que;
bool ans[N];

int main(){
    cin>>T;
    while(T--){
        scanf("%d",&n);
        m=n*2;
        for(int i=1;i<=m;i++) scanf("%d",&a[i]);
        for(int i=1;i<=m;i++) ans[i]=0;
        
        while(que.size()) que.pop();
        que.push({-INF,0});
        
        int cnt=0;
        for(int i=m;i>=1;i--){
            int x=a[i];
            
            if(cnt){
                ans[i]=1;
                que.push({-x,i});
                cnt--;
            }
            else{
                pii u=que.top();
                if(x>-u.first){
                    ans[u.second]=0;
                    que.pop();
                    
                    ans[i]=1;
                    que.push({-x,i});
                }
                
                cnt++;
            }
        }
        
        for(int i=1;i<=m;i++) if(ans[i]) printf("%d ",i);
        printf("\n");
    }
    
    
}