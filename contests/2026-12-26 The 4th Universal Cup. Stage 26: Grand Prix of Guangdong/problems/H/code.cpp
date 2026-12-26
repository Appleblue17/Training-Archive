#include<bits/stdc++.h>
using namespace std;
const int N=330;
int T,n,m;
int p[N],s[N];

vector <int> ANS;


int pos[N],mp[N],id;
int a[N];

vector <int> F[N],G[N];
bool solve1(){
    for(int i=1;i<=n;i++) F[i].clear(),G[i].clear();
    
    id=0;
    for(int i=0;i+4<=m;i+=4){
        pos[++id]=i+1;
        pos[++id]=i+4;
    }
    pos[++id]=m-1;
    
    for(int i=0;i+4<=m;i+=4){
        pos[++id]=i+2;
        pos[++id]=i+3;
    }
    pos[++id]=m;
    
    // for(int i=1;i<=m;i++) cout<<pos[i]<<" "; cout<<endl;
    for(int i=1;i<=m;i++) mp[pos[i]]=i;
    for(int i=1;i<=m;i++) a[i]=mp[p[pos[i]]];
    // for(int i=1;i<=m;i++) cout<<a[i]<<" "; cout<<endl;
    
    
    for(int t=1;t<=n;t++){
        for(int i=2;i<m;i+=2){
            if(a[i]>a[i+1]){
                swap(a[i],a[i+1]);
                // cout<<" swapA "<<i<<" "<<pos[i]<<endl;
                F[t].push_back(pos[i]);
            }
        }
        for(int i=1;i<m;i+=2){
            if(a[i]>a[i+1]){
                swap(a[i],a[i+1]);
                // cout<<" swapB "<<i<<" "<<pos[i]+1<<endl;
                G[t].push_back(pos[i]+1);
            }
        }
    }
    
    for(int t=1;t<=n;t++){
        for(int x: F[t]) ANS.push_back(x);
        ANS.push_back(1);
        
        for(int x: G[t]) ANS.push_back(x);
        ANS.push_back(1);
    }
    
    // for(int i=1;i<=m;i++) cout<<a[i]<<" "; cout<<endl;
    return 1;
}

bool solve2(){
    for(int i=1;i<=n;i++) F[i].clear(),G[i].clear();
    for(int i=1;i<=m;i++) pos[i]=mp[i]=0;
    
    id=0;
    for(int i=0;i+4<=m;i+=4){
        pos[++id]=i+1;
        pos[++id]=i+4;
    }
    pos[++id]=m-1;
    
    // for(int i=1;i<=n;i++) cout<<pos[i]<<" "; cout<<endl;
    for(int i=1;i<=n;i++) mp[pos[i]]=i;
    for(int i=1;i<=n;i++){
        a[i]=mp[p[pos[i]]];
        if(!a[i]) return 0;
    }
    // for(int i=1;i<=n;i++) cout<<a[i]<<" "; cout<<endl;
    
    for(int t=1;t<=n;t++){
        for(int i=2;i<n;i+=2){
            if(a[i]>a[i+1]){
                swap(a[i],a[i+1]);
                // cout<<" swapA "<<i<<" "<<pos[i]<<endl;
                F[t].push_back(pos[i]);
            }
        }
        for(int i=1;i<n;i+=2){
            if(a[i]>a[i+1]){
                swap(a[i],a[i+1]);
                // cout<<" swapB "<<i<<" "<<pos[i]+1<<endl;
                G[t].push_back(pos[i]+1);
            }
        }
    }
    
    // ---------------------------------------
    
    for(int i=1;i<=m;i++) pos[i]=mp[i]=0;
    
    id=0;
    for(int i=0;i+4<=m;i+=4){
        pos[++id]=i+2;
        pos[++id]=i+3;
    }
    pos[++id]=m;
    
    // for(int i=1;i<=n;i++) cout<<pos[i]<<" "; cout<<endl;
    for(int i=1;i<=n;i++) mp[pos[i]]=i;
    for(int i=1;i<=n;i++){
        a[i]=mp[p[pos[i]]];
        if(!a[i]) return 0;
    }
    // for(int i=1;i<=n;i++) cout<<a[i]<<" "; cout<<endl;
    
    for(int t=1;t<=n;t++){
        for(int i=1;i<n;i+=2){
            if(a[i]>a[i+1]){
                swap(a[i],a[i+1]);
                // cout<<" swapA "<<i<<" "<<pos[i]<<endl;
                F[t].push_back(pos[i]);
            }
        }
        for(int i=2;i<n;i+=2){
            if(a[i]>a[i+1]){
                swap(a[i],a[i+1]);
                // cout<<" swapB "<<i<<" "<<pos[i]+1<<endl;
                G[t].push_back(pos[i]+1);
            }
        }
    }
    // for(int i=1;i<=n;i++) cout<<a[i]<<" "; cout<<endl;
    
    
    
    
    for(int t=1;t<n;t++){
        for(int x: F[t]) ANS.push_back(x);
        ANS.push_back(1);
        
        for(int x: G[t]) ANS.push_back(x);
        ANS.push_back(1);
    }
    
    return 1;
}



int q[N];
void check(){
    for(int i=1;i<=m;i++) q[i]=p[i];
    
    for(int x: ANS){
        if(x==1){
            for(int i=1;i<m;i+=2) swap(q[i],q[i+1]);
        }
        else{
            swap(q[x],q[x%m+1]);
        }
    }
    cout<<"check: ";
    for(int i=1;i<=m;i++) cout<<q[i]<<" "; cout<<endl;
    
}

int main(){
    scanf("%d", &T);
    while(T--){
        scanf("%d",&n);
        m=2*n;
        for(int i=1;i<=m;i++) scanf("%d",&p[i]);
        ANS.clear();
        
        bool fl;
        if(n & 1) fl=solve1();
        else{
            fl=solve2();
            if(!fl){
                ANS.clear(); ANS.push_back(1);
                for(int i=1;i<m;i+=2) swap(p[i],p[i+1]);
                fl=solve2();
                for(int i=1;i<m;i+=2) swap(p[i],p[i+1]);
                // ANS.pop_back();
            }
        }
        
        if(!fl) printf("NO\n");
        else{
            printf("YES\n");
            printf("%d\n",ANS.size());
            for(int x: ANS) printf("%d ",x);
            printf("\n");
            
            // check();
        }
        
    }
}