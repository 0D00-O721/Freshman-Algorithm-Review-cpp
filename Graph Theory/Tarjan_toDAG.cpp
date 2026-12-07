#include<bits/stdc++.h>
using namespace std;
//tarjan缩点+DAG上的dp（不建新图）
const int N = 1e5 + 10;
vector<int> e[N], scc[N];
stack<int> stk;
int w[N], instk[N], inscc[N], dp[N];  //点权、栈标记、每个点所属的scc、每个scc的dp值
int dfn[N], low[N];
int n,m,cnt,tim;

void tarjan(int u){
    dfn[u] = low[u] = ++tim;    //盖戳进栈
    stk.push(u);
    instk[u] = 1;
    for(auto v:e[u]){
        if(!dfn[v]){
            tarjan(v);
            low[u] = min(low[v], low[u]);
        }else if(instk[v]){
            low[u] = min(dfn[v], low[u]);
        }
    }
    if(dfn[u]==low[u]){
        cnt++;
        while(stk.size()){
            int v = stk.top();
            stk.pop();
            instk[v] = 0;
            scc[cnt].push_back(v);  //双向存储
            inscc[v] = cnt;
            if(v==u) break;
        }
    }
}

void dag_dp(){
    for (int i = cnt; i >= 1; i--){ //从大到小遍历（拓扑序）
        for(auto v:scc[i]) 
            dp[i] += w[v];          //计算SCC内点权和

        for(auto v:scc[i])          //对外部的贡献
            for(auto k:e[v])        //寻找出SCC的边
                if(inscc[k]<i) dp[inscc[k]] = max(dp[i], dp[inscc[k]]); //最大路径dp
    }
}

int main(){
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n;i++)
        scanf("%d", &w[i]);

    for (int i = 1; i <= m;i++){
        int u, v;
        scanf("%d%d", &u, &v);
        e[u].push_back(v);
    }

    for (int i = 1; i <= n;i++)
        if(!dfn[i]) tarjan(i);

    dag_dp();

    int maxn = -1;
    for (int i = 1; i <= cnt;i++)
        maxn = max(maxn, dp[i]);    //取所有路径的最大值

    printf("%d\n", maxn);
    return 0;
}