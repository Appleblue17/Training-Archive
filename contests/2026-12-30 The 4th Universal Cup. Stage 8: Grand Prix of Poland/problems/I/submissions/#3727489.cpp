#include <bits/stdc++.h>
using namespace std;
const int N=4e5+5,INF=1e9;

string dict[29] = {"","UW","UJ","UWR","MAP","PW","AGH","PG","NLU","PUT","PO","PWR","SGGW","UMCS","UR","ZUT","DTP","GOO","HUA","KUL","PL","PM","PS","UAM","UG","UMK","UO","WAT"};

int cnt[29] = {0,11,9,8,7,6,5,4,3,3,2,2,2,2,2,2,1,1,1,1,1,1,1,1,1,1,1,1};

int dir[9][2] = {
    {-1,-1},
    {-1,0},
    {-1,1},
    {0,-1},
    {0,0},
    {0,1},
    {1,-1},
    {1,0},
    {1,1}
};

vector<int> put;
int n,ans[11][11];
string st;
int tar;

signed main(){
    assert(dict[27] == "WAT");assert(dict[28]=="");
    assert(cnt[27]==1);assert(cnt[28]==0);
    cin >> st;
    //int tmp=0;
    for(int i=1;i<=27;i++){
        //tmp+=cnt[i];
        if(dict[i] == st){
            tar = i;
        }
    }
    //assert(tmp == 79);
    cnt[tar]--;ans[1][1]=tar;
    
    for(int i=1;i<=27;i++){
        for(int j=1;j<=cnt[i];j++){
            put.push_back(i);
        }
    }
    
    for(int v:put){
        bool s=0;
        for(int i=1;i<=8;i++){
            for(int j=1;j<=10;j++){
                if(ans[i][j])continue;
                bool f=0;
                for(int o=0;o<9;o++){
                    if(ans[i+dir[o][0]][j+dir[o][1]] == v)f=1;
                }
                if(!f){
                    ans[i][j] = v;
                    s=1;
                    break;
                }
            }
            if(s)break;
        }
    }
    
        for(int i=1;i<=8;i++){
            for(int j=1;j<=10;j++){
                cout << dict[ans[i][j]] << ' ';
            }
            cout << endl;
        }
    
}