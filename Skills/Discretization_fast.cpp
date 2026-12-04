#include<bits/stdc++.h>
using namespace std;
//离散化(快速版)
const int N = 1e5 + 10;
int a[N];
int ans[N];
vector<int> v;
int t, n;

bool cmp(int i,int j){
    return a[i] < a[j];
}

int main(){
    scanf("%d", &t);
    while(t--){
        v.clear();
        scanf("%d", &n);
        for (int i = 1; i <= n;i++){
            scanf("%d", &a[i]);
            v.push_back(i);
        }
        
        //按下标排序
        sort(v.begin(), v.end(), cmp);

        //覆写
        int idx = 1;    //相同值共享一个编号
        ans[v[0]] = idx;
        for (int i = 1; i < n;i++){
            if(a[v[i]]!=a[v[i-1]]) idx++;
            ans[v[i]] = idx;
        }
        
        for (int i = 1; i <= n;i++) printf("%d ", ans[i]);
        printf("\n");
    }
    return 0;
}