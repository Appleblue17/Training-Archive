#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5,INF=1e9;
int n;
char s[10];
int pre(int x){
    if(x==0) return 9;
    return x-1;
}
int nxt(int x){
    if(x==9) return 0;
    return x+1;
}
int pw[10];
int dis[N];
int sum[50];
signed main(){
    scanf("%d", &n);
    pw[0]=1; for(int i=1; i<5; ++i) pw[i]=pw[i-1]*10;
    for(int i=0; i<=99999; ++i) dis[i]=26, ++sum[26];
    int mx=26;
    while(n--){
        scanf("%s", s+1);
        int num=0;
        for(int i=1; i<=5; ++i){
            num*=10;
            num+=s[i]-'0';
        }
        queue<int> que;
        --sum[dis[num]];
        dis[num]=0;
        ++sum[0];
        que.push(num);
        while(!que.empty()){
            int x=que.front(); que.pop();
            for(int i=0; i<5; ++i){
                int c=(x/pw[i])%10;
                int y=x-c*pw[i]+pre(c)*pw[i]; 
                if(dis[y]>dis[x]+1){
                    --sum[dis[y]];
                    dis[y]=dis[x]+1;
                    ++sum[dis[y]];
                    que.push(y);
                }
                y=x-c*pw[i]+nxt(c)*pw[i]; 
                if(dis[y]>dis[x]+1){
                    --sum[dis[y]];
                    dis[y]=dis[x]+1;
                    ++sum[dis[y]];
                    que.push(y);
                }
            }
        }
        while(!sum[mx]) --mx;
        printf("%d %d\n", mx, sum[mx]);
    }
}