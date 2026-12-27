#include <bits/stdc++.h>
using namespace std;
#define pii pair<int,int>
const int N=1e5+5,INF=1e9;
int T,n,A,B;
double a,b,c;
char s[2][N];

int main(){
    //cin>>T;
    T=1;
    while(T--){
        scanf("%d%d%d",&n,&A,&B);
        scanf("%s",s[0]+1);
        scanf("%s",s[1]+1);
        a=b=c=0;
        for(int i=1;i<=n;i++){
            if(s[0][i] == '0' && s[1][i] == '0')c++;
            else if(s[0][i] == '0' && s[1][i] == '1')a++;
            else if(s[0][i] == '1' && s[1][i] == '0')b++;
        }
        double t=1,ans = c;
        if(A > 0)ans *= (t-A/(a+c));
        if(B > 0)ans *= (t-B/(b+c));
        printf("%.9lf\n",(double)n-ans);
        
    }
    
    
}