#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 8000000,M = 8000000;
int n,ans,f[N],bp[N],mx,mint,mint2;

int dict[21] = {6,7,5,4,3,2,11,13,19,23,29,31,37,41,43,47,53,59,61,67,-1};

//double mn;
int cbest = 1e18;

unordered_map<int,int> ma;

void solve(int n,int cost,const int& mint){
    if(ma.find(n)!=ma.end()&&ma[n]<=cost) return;
    ma[n]=cost;
    if(n < M){
        cbest = min(cbest,cost + f[n]);
        return;
    }
    
    double mn = mint + log((n)/(double)M)/log((double)6)*8;
    mn = 0;
    if(mn + cost > cbest){
        return;
    }
    
    for(int o=0;o<21;o++){
        if(dict[o] == -1){
            solve(n-1,cost+1,mint);
        }
        else{
            if(n%dict[o] == 0)solve(n/dict[o],cost+dict[o]+2,mint);
        }
    }
}

signed main(){
    cin >> n;
    memset(f,48,sizeof(f));
    f[0]=0;
    mint = 1e18;
    mint2 = 1e18;
    
    for(int i=1;i<N;i++){
        f[i]=min(f[i],f[i-1]+1);
        if(i >= M*0.9 && i < M)mint = min(mint,f[i]);
        if(i >= M/23 && i < M)mint2 = min(mint2,f[i]);
        /*if(f[i-1]+1 < f[i]){
            bp[i] = 0;
        }*/
        //mx = max(mx,bp[i]);
        
        for(int k=2;i*k<N;k++){
            if(f[i]+k+2 < f[i*k]){
                bp[i*k] = k;
                f[i*k] = f[i]+k+2;
            }
        }
    }
    //mint2=0;
    //printf("%lld %lld\n",mint,mint2);
    /*for(int i=1000000;i<N;i++){
        if(i%6 == 0 && f[i] != f[i/6]+8){
            printf("not ideal for i=%lld,bp=%lld\n",i,bp[i]);
        }
    }*/
    /*for(int i=N-1;N-i<=1000;i--){
        cbest=1e18;
        ma.clear();
        solve(i,0,mint2);
        int t = cbest;
        if(t != f[i])printf("WA i=%lld,f=%lld,solve=%lld\n",i,f[i],t);
        //printf("i=%lld,%lld %lld %lld\n",i,i<N?f[i]:-1,solve(i,1e18,mint),solve(i,1e18,mint2));
    }*/
   

    /*cbest=1e18;
    ma.clear();
    solve(4999344,0,mint2);
    cout << cbest << endl;*/
    /*int chk[4] = {999999999997,999999999993,999999999987,999999999983};
    for(int o=0;o<4;o++){
        int i = chk[o];
        printf("i=%lld,%lld %lld %lld\n",i,i<N?f[i]:-1,solve(i,1e18,mint),solve(i,1e18,mint2));
    }*/
    cbest = 1e18;
    ma.clear();
    solve(n,0,mint2);
    printf("%lld\n",cbest);
    
}