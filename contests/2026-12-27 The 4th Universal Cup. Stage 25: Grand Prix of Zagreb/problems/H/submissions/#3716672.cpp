#include <bits/stdc++.h>
using namespace std;
const int N=1e6+5;
char s[N];
int n;
int suf[N];
int p[N];
inline bool cmp(int x, int y){
    if(x==y) return false;
    int len=suf[x];
    if(len>=y-x+1) return false;
    return s[x+len]<s[x+len-1];
}
void solve(){
    scanf("%s", s+1);
    n=strlen(s+1);
    suf[n]=1;
    for(int i=n-1; i>=1; --i){
        if(s[i]==s[i+1]){
            suf[i]=suf[i+1]+1;
        }
        else{
            suf[i]=1;
        }
    }
    for(int i=1; i<=n; ++i) p[i]=i;
    sort(p+1, p+n+1, [&](int x, int y){
        if(x<y) return cmp(x, y);
        return !cmp(y, x);
    });
    int msk=p[(n+1)/2];
    for(int i=1; i<=n; ++i){
        if(i==msk) continue;
        putchar(s[i]);
    }
    putchar('\n');
}
int main(){
    int T;
    scanf("%d", &T);
    while(T--){
        solve();
    }
    
    
}