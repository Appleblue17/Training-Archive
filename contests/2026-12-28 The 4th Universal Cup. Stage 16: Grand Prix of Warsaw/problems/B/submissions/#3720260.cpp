#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+5;
int n;
char S[N],T[N];

int buc1[N],buc2[N];

vector <int> P,Q;

signed main(){
    scanf("%lld\n%s\n%s",&n,S+1,T+1);
    S[0]='1',S[n]='1';
    T[0]='1',T[n]='1';
    
    int lst=0;
    for(int i=1;i<=n+1;i++){
        if(S[i]=='1') buc1[i-lst]^=1,lst=i;
    }
    lst=0;
    for(int i=1;i<=n+1;i++){
        if(T[i]=='1') buc2[i-lst]^=1,lst=i;
    }
    
    for(int i=1;i<=n;i++) if(buc1[i]) P.push_back(i);
    for(int i=1;i<=n;i++) if(buc2[i]) Q.push_back(i);
    // for(int x: P) cout<<x<<" "; cout<<endl;
    // for(int x: Q) cout<<x<<" "; cout<<endl;
    int tot=0;
    for(int x: P){
        for(int y: Q){
            tot^=x*y;
        }
    }
    cout<<tot;
    
}