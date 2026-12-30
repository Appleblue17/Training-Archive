#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5,INF=1e9;
int n;

signed main(){
    scanf("%d", &n);
    int t=600, x;
    while(n--){
        scanf("%d", &x);
        t-=x;
    }
    printf("%d\n", t);
}