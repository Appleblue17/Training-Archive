#include<bits/stdc++.h>
using namespace std;
#define N 3100
const bool DEBUG=0;

int n,m,tar,l[N],rd;
vector<int> q;
int ans[N];
int T;

mt19937 rng(3);
int Q(vector<int>& q){
	if(rd>T*568*4)exit(0);
	rd++;
	if(DEBUG){
		//printf("query round %d,",rd);
		int ret=0;
		for(int v:q){
			//printf("v=%d(truth=%d),",v,l[v]);
			if(l[v]){
				ret += rng()%2;
			}
		}
		//printf("answer=%d\n",ret);fflush(stdout);
		return ret;
	}
	printf("? %d ",q.size());
	for(int i=0;i<q.size();i++){
		printf("%d ",q[i]);
	}
	printf("\n");fflush(stdout);
	int ret=0;scanf("%d",&ret);return ret;
}
int solve(vector<int>& q,int k){
	int yk = k;
	int n = q.size();
	/*if(n == k){
		for(int v:q)ans[v]=1;
		q.clear();
		return;
	}*/
	
	while(k>0){

		int tmp=0;
	for(int v:q){
		if(l[v])tmp++;
	}
	if(DEBUG && tmp < k){
		printf("WRONG!!!real %d to find k=%d\n",tmp,k);
	}

		n = q.size();
		if(n == k){
			for(int v:q)ans[v]=1;
			q.clear();
			return yk;
		}
		int m = max(1,(n)/(k+1));
		if(k == 1)m = (n+1)/3;//m<=n
		//else if(k == 2)m = n;
		//printf("solve n=%d,k=%d,m=%d\n",n,k,m);

		vector<int> nq;
		for(int i=0;i<m;i++){
			nq.push_back(q[i]);
		}
		q.erase(q.begin(),q.begin()+m);
		int c = Q(nq);
		//if(c>k)c=k;//can't pass
		/*
		query round 65,v=75(truth=1),v=76(truth=0),v=77(truth=1),v=78(truth=0),v=79(truth=0),v=80(truth=0),v=81(truth=0),v=82(truth=1),v=83(truth=0),v=84(truth=1),v=85(truth=0),v=86(truth=0),v=87(truth=0),answer=1
solve n=13,k=1,m=4
query round 66,v=75(truth=1),v=76(truth=0),v=77(truth=1),v=78(truth=0),answer=2
solve n=4,k=2,m=4
query round 67,v=75(truth=1),v=76(truth=0),v=77(truth=1),v=78(truth=0),answer=0
		*/
		//k -= c;
		//printf("solve*** n=%d,k=%d,m=%d\n",n,k,m);
		if(c>0){
			k -= solve(nq,c);
		}
		for(int v:nq){
			q.push_back(v);
		}
	}
	return yk-k;
}
signed main(){
	cin >> T;for(int i=1;i<=T;i++){
		int n=0;
		memset(ans,0,sizeof(ans));
		if(DEBUG){
			n=300;
			memset(l,0,sizeof(l));
			for(int i=1;i<=300;i++){
				if(i<=48)l[i]=1;
			}
			shuffle(l+1,l+300+1,rng);
		}
		else cin >> n;
		q.clear();for(int i=1;i<=n;i++)q.push_back(i);
		solve(q,48);
		if(DEBUG)cout << rd/(double)T << endl;
		printf("! ");
		for(int i=1;i<=300;i++){
			printf("%d",ans[i]);
		}
		printf("\n");fflush(stdout);
		char s[5];
		if(!DEBUG)scanf("%s",s);
	}
}
