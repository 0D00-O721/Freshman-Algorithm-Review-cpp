#include<bits/stdc++.h>
using namespace std;
const int N = 1e5;
const double inf = 1e7;
//状压DP
double dp[N][20];   //在状态i下最后经过j点 的最短路径长度
struct point{
    double x, y;
} p[20];
int n;
int lst; //最大状态

double dis(int u,int v){
    return sqrt((p[u].x - p[v].x) * (p[u].x - p[v].x) 
              + (p[u].y - p[v].y) * (p[u].y - p[v].y));
}

int cnt_1(int x){
    int cnt = 0;
    while(x){
        if(x&1) cnt++;
        x >>= 1;
    }
    return cnt;
}

void compressDP(){
    //初始化
    for (int i = 0; i <= lst;i++){
        for (int j = 0; j < 20;j++){
            dp[i][j] = inf;
        }
    }
    //把从原点到第一个点的距离先初始化
    for(int i=1;i<=n;i++)
        dp[1<<(i-1)][i] = dis(0, i);
    
    for (int i = 1; i < n; i++){
        //枚举状态，保留合法状态
        for (int st = 1; st <= lst;st++){
            if(cnt_1(st)!=i) continue;
            //枚举起点终点，进行转移
            for (int f = 1; f <= n; f++){   //f:起点，若起点不在状态内就跳过
                int df = 1 << (f - 1);
                if ((df | st) != st) continue;
                for (int t = 1; t <= n; t++){  //t:终点，若终点已经在状态内则跳过
                    int dt = 1 << (t - 1);
                    if((dt|st) == st) continue;
                    //状态转移
                    dp[dt | st][t] = min(dp[dt | st][t], dp[st][f] + dis(f, t));
                }
            }
        }
    }
}

int main(){
    scanf("%d", &n);
    lst = (1 << n) - 1;
    for (int i = 1; i <= n;i++)
        scanf("%lf%lf", &p[i].x, &p[i].y);
    p[0].x = p[0].y = 0;

    compressDP();

    //汇总答案
    double minn = inf;
    for (int i = 1; i <= n;i++)
        minn = min(minn, dp[lst][i]);
    printf("%.2lf", minn);
    return 0;
}