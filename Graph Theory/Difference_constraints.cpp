#include<bits/stdc++.h>
using namespace std;
const int N=1e4+10;
const int inf=2e9
struct node{
    int v,w;
};
vector <node> e[N];
int Inq[N],d[N],cnt[N];
int n, m;

bool SPFA(){
    for(int i=1;i<=n;i++) d[i]=inf;
    queue <int> q;
    q.push(0);
    cnt[0]++;
    Inq[0]=1;
    while(q.size()){
        int u=q.front();
        q.pop();
        Inq[u]=0;
        for(auto ed:e[u]){
            int w=ed.w,v=ed.v;
            if(d[u]+w<d[v]){
                d[v]=d[u]+w; //松弛操作
                if(!Inq[v]){
                    q.push(v);
                    cnt[v]++;
                    Inq[v]=1;
                    //如果一个点入队次数超过n说明存在负环
                    if(cnt[v]>n) return 0;
                }
            }
        }
    }
    return 1;
}

int main(){
    scanf("%d%d",&n,&m);
    //建立不等式
    for(int i=1,u,v,w;i<=m;i++){
        scanf("%d%d%d",&u,&v,&w);
        e[v].push_back({u,w});
    }
    //建立超级源点
    for (int i = 1; i <= n;i++) e[0].push_back({i, 0});
    if(!SPFA()){
        printf("NO SOLUTION");
    }else{
        int minn = inf;
        for (int i = 1; i <= n;i++) minn = min(minn, d[i]);
        for (int i = 1; i <= n;i++) printf("%d\n", d[i] - minn);
    }
    return 0;
}