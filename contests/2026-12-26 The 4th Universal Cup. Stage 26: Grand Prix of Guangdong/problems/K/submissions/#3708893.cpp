#include<bits/stdc++.h>
using namespace std;
const int N = 5100;
int T, k, n;

char s[N];
vector<int> ans[2];

void solve(){
    scanf("%d%d",&n,&k);
    scanf("%s",s+1);
    stack<int> st;
    ans[0].clear();ans[1].clear();
    //cout << n << ' ' << k << endl;
    if(k == 1 && s[1] == '0'){
        printf("-1\n");
        return;
    }
    for(int i=1;i<=n;i++){
        if(i < k && s[i] == '1'){
            printf("-1\n");
            return;
        }
        else if(i < k && s[i] == '0'){
            st.push(i);
            ans[0].push_back(1);
            ans[1].push_back(i);
        }
        //cout << i << ' ' << k << endl;
        if(i >= k){
            if(s[i] == '1'){
                while(st.size() >= k){
                    int u = st.top();
                    st.pop();
                    ans[0].push_back(-1);
                    ans[1].push_back(u);
                    
                }
                st.push(i);
                ans[0].push_back(1);
                ans[1].push_back(i);
                //cout << 1 << ' ' << i << endl;
            }
            else{
                if(st.size() == k-1){
                    int u = st.top();
                    st.pop();
                    ans[0].push_back(-1);
                    ans[1].push_back(u);
                    st.push(i);
                    ans[0].push_back(1);
                    ans[1].push_back(i);
                }
                else{
                    st.push(i);
                    ans[0].push_back(1);
                    ans[1].push_back(i);
                }
            }
        }
        
        
        
    }
    //cout << '*' << endl;
    int l = ans[0].size();
    printf("%d\n",l);
    for(int i=0;i<l;i++){
        if(ans[0][i] == 1){
            printf("I ");
        }
        else{
            printf("O ");
        }
        printf("%d\n",ans[1][i]);
    }
}

int main(){
    //cout << '*' << endl;
    scanf("%d", &T);
    //cout << T << endl;
    while(T--){
        solve();
    }
    //fflush(stdout);
}