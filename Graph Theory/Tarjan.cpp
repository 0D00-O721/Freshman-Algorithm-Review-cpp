#include<bits/stdc++.h>
using namespace std;
const int N = 1e4 + 10;
vector<int> e[N];
vector<int> scc[N];
stack<int> stk;
int dfn[N], low[N], instk[N];
int n, m, tim, cnt;
int od[N];

void tarjan(int u){ 
    dfn[u] = low[u] = ++tim;    // 盖戳进栈
    stk.push(u);
    instk[u] = 1;
    for(auto v:e[u]){   
        if(!dfn[v]){    // 没被访问则访问
            tarjan(v);
            low[u] = min(low[u], low[v]);   // 更新low
        }else if(instk[v]){
            low[u] = min(low[u], dfn[v]);   // 被访问过则直接更新low
        }
    }
    if(dfn[u]==low[u]){     // low=dfn,则为一个SCC的父节点
        cnt++;
        while(stk.size()){  // 弹出栈内从最外到u的所有点，即为一个scc
            int v = stk.top();
            stk.pop();
            scc[cnt].push_back(v);
            instk[v] = 0;
            if(v==u) break;
        }
    }
}

int main(){
    scanf("%d%d", &n, &m);
    for (int i = 1,u,v; i<= m;i++){
        scanf("%d%d", &u, &v);
        e[u].push_back(v);
    }
    for (int i = 1; i <= n;i++){
        if(!dfn[i]) tarjan(i);
    }
    
    for (int i = 1; i <= cnt;i++){
        sort(scc[i].begin(), scc[i].end());
        od[scc[i][0]] = i;
    }

    printf("%d\n", cnt);
    for (int i = 1; i <=n;i++){
        if(!od[i]) continue;
        for(auto v:scc[od[i]]) printf("%d ", v);
        printf("\n");
    }

    return 0;
}