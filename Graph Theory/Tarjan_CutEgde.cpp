#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
//Tarjan 求割边
vector<pair<int, int>> ce; //记录割边

int h[N],cnt;   //链式前向星（应对重边）
struct line{
    int nxt, to, idx;
} l[N];

void link(int u,int v,int idx){
    l[++cnt] = (line){h[u], v, idx};    //idx：这条边属于哪条无向边
    h[u] = cnt;
}

int low[N], dfn[N], tim;
int n, m;

void tarjan(int u,int lst){
    low[u] = dfn[u] = ++tim;
    for (int l1 = h[u]; l1!=0; l1 = l[l1].nxt){ //遍历u的出边
        //如果出边和上一次传进来的入边同属一条无向边，则说明重复，跳过
        if(l[l1].idx==l[lst].idx) continue;
        int v = l[l1].to;
        if(!dfn[v]){
            tarjan(v, l1);
            low[u] = min(low[u], low[v]);
            //核心:low[v]>dfn[u]说明已经和子树独立，为割边
            if(low[v]>dfn[u]) ce.push_back({u, v});
        }else{
            low[u] = min(low[u], dfn[v]);   //回边不可能是割边
        }
    }
}

int main(){
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m;i++){
        int u, v;
        scanf("%d%d", &u, &v);
        link(u, v, i);
        link(v, u, i);
    }
    for (int i = 1; i <= n;i++){
        if(!dfn[i]) tarjan(i, 0);
    }
    sort(ce.begin(), ce.end());

    for(auto e:ce)
        printf("%d %d\n", e.first, e.second);
    
    return 0;
}