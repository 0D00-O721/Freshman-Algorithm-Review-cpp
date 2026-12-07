#include<bits/stdc++.h>
using namespace std;
//Tarjan求割点
const int N = 1e5 + 10;
vector<int> e[N];
vector<int> EP;
int low[N], dfn[N], tim;
int n, m, sum;

void tarjan(int u, int fa, bool isFa){
    dfn[u] = low[u] = ++tim;
    int cnt = 0;
    bool ep = false;
    for(auto v:e[u]){
        if(v==fa) continue;
        if(!dfn[v]){
            cnt++;
            tarjan(v, u, 0);
            low[u] = min(low[u], low[v]);
            //核心：只要有一个子树v没法与u及以上建立回溯，则u为割点
            if(low[v]>=dfn[u]) ep = true;
        }else{
            low[u] = min(low[u], dfn[v]);
        }
    }
    //特判：根节点只要子树数量>=2则就是割点
    if(isFa){if(cnt>=2) EP.push_back(u);}
    else{if(ep) EP.push_back(u);}
}

int main(){
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m;i++){
        int u, v;
        scanf("%d%d", &u, &v);
        e[u].push_back(v);
        e[v].push_back(u);
    }

    for (int i = 1; i <= n;i++){
        if(!dfn[i]) tarjan(i, 0, 1);
    }

    sort(EP.begin(), EP.end());
    printf("%d\n", EP.size());
    for(auto e:EP){
        printf("%d ",e);
    }
    return 0;
}