#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5000000,M = 500;
int n,ans,f[N],bp[N],mx,mint,mint2;

int dict[13] = {6,7,5,4,3,2,11,13,19,23,29,31,-1};

double mn;

unordered_map<int,int> ma;

int solve(int n,const int& bgt,const int& mint){
    if(ma[n])return ma[n];
    if(n < M)return f[n];
    int ret = 1e18;
    
    mn = mint + log((n)/(double)M)/log((double)6)*0;
    assert(mn==0);
    printf("solve %lld,mn=%.3lf,bgt=%lld\n",n,mn,bgt);
    if(mn > bgt)return 1e18;
    
    //ret = min(ret,solve(n-1)+1);
    for(int o=0;o<13;o++){
        if(dict[o] == -1){
            
            
            ret = min(ret,solve(n-1,min(bgt,ret)-1,mint)+1);
        }
        else if(n%dict[o] == 0){
            //mn = mint + log((n/dict[o])/(double)M)/log((double)6)*8 + dict[o]+2;
            //printf("solve %lld,mn=%.3lf,ret=%lld\n",n,mn,ret);
            ret = min(ret,solve(n/dict[o],min(bgt,ret)-dict[o]-2,mint)+dict[o]+2);
        }
    }
    if(ret <= 1e17)ma[n] = ret;
    return ret;
}

signed main(){
    cin >> n;
    memset(f,48,sizeof(f));
    f[1]=1;
    mint = 1e18;
    mint2 = 1e18;
    for(int i=2;i<N;i++){
        if(i >= M*0.9 && i < M)mint = min(mint,f[i]);
        if(i >= M/53 && i < M)mint2 = min(mint2,f[i]);
        /*if(f[i-1]+1 < f[i]){
            bp[i] = 0;
        }*/
        //mx = max(mx,bp[i]);
        f[i]=min(f[i],f[i-1]+1);
        for(int k=2;i*k<N;k++){
            if(f[i]+k+2 < f[i*k]){
                bp[i*k] = k;
                f[i*k] = f[i]+k+2;
            }
        }
    }
    mint2=0;
    //printf("%lld %lld\n",mint,mint2);
    /*for(int i=1000000;i<N;i++){
        if(i%6 == 0 && f[i] != f[i/6]+8){
            printf("not ideal for i=%lld,bp=%lld\n",i,bp[i]);
        }
    }*/
    /*for(int i=N-1;N-i<=1000;i--){
        ma.clear();
        int t = solve(i,1e18,mint2);
        if(t != f[i])printf("WA i=%lld,f=%lld,solve=%lld\n",i,f[i],t);
        //printf("i=%lld,%lld %lld %lld\n",i,i<N?f[i]:-1,solve(i,1e18,mint),solve(i,1e18,mint2));
    }*/
   
    int i = 4999546;
    solve(i,1e18,mint2);
    //cout << bp[9999344] << endl;
    /*int chk[4] = {999999999997,999999999993,999999999987,999999999983};
    for(int o=0;o<4;o++){
        int i = chk[o];
        printf("i=%lld,%lld %lld %lld\n",i,i<N?f[i]:-1,solve(i,1e18,mint),solve(i,1e18,mint2));
    }*/
    
    printf("%lld\n",solve(n,1e18,mint2));
    
}