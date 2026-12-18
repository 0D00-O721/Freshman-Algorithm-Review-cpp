#include<bits/stdc++.h>
using namespace std; //2-sat建图问题
const int N = 3e6 + 10;
vector<int> e[N]; //两倍图空间，i代表i的取假节点、i+n代表i取真
stack<int> stk;
vector<int> scc[N];
int dfn[N], low[N], instk[N], inscc[N];
int n, m, cnt, tim;

//根据条件 “命题u取b1或命题v取b2” 建图
void link(int u,int b1,int v,int b2){
    if(b1&&b2){ //u真或v真：u假->v真；u真->v假，之后同理
        e[u].push_back(v + n);
        e[v].push_back(u + n);
    }else if(!b1 && !b2){
        e[u + n].push_back(v);
        e[v + n].push_back(u);
    }else if(b1 && !b2){
        e[u].push_back(v);
        e[v + n].push_back(u + n);
    }else{
        e[u + n].push_back(v + n);
        e[v].push_back(u);
    }
}

//求出所有scc，标注每个点属于哪个scc
void tarjan(int u){
    dfn[u] = low[u] = ++tim;
    stk.push(u);
    instk[u] = 1;
    for(auto v:e[u]){
        if(!dfn[v]){
            tarjan(v);
            low[u] = min(low[u], low[v]);
        }else if(instk[v]){
            low[u] = min(low[u], dfn[v]);
        }
    }
    if(low[u]==dfn[u]){
        cnt++;
        while (stk.size()){
            int v = stk.top();
            stk.pop();
            instk[v] = 0;
            scc[cnt].push_back(v);
            inscc[v] = cnt;
            if (v == u) break;
        }
    }
}

int main(){
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m;i++){
        int u, b1, v, b2;
        scanf("%d%d%d%d", &u, &b1, &v, &b2);
        link(u, b1, v, b2);
    }
    for (int i = 1; i <= 2 * n;i++){
        if(!dfn[i]) tarjan(i);
    }
    //如果一命题的TF两面在同一个scc，则无解
    for (int i = 1; i <= n;i++){
        if(inscc[i]==inscc[i+n]){
            printf("IMPOSSIBLE\n");
            return 0;
        }
    }
    printf("POSSIBLE\n");
    //否则判断：一个命题的哪边位于更深的scc(编号更小)则取这一边成立
    for (int i = n+1; i <= 2*n;i++){
        if(inscc[i]<inscc[i-n]) printf("1 ");
        else printf("0 ");
    }
    return 0;
}