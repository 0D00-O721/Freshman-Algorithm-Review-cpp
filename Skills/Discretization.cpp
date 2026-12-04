#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
//离散化
vector<int> v;
int a[N];
int t,n;
int main(){
    scanf("%d", &t);
    while(t--){
        v.clear();
        scanf("%d", &n);
        for (int i = 1; i <= n;i++){
            scanf("%d", &a[i]);
            v.push_back(a[i]);
        }
        sort(v.begin(), v.end());
        auto last = unique(v.begin(), v.end()); //unique返回逻辑末尾迭代器
        v.erase(last, v.end());     //去除无用数据

        for (int i = 1; i <= n;i++){
            //lowerbound返回目标元素迭代器，迭代器相减得到指针差值
            int idx = lower_bound(v.begin(), v.end(), a[i]) - v.begin() + 1;
            printf("%d ", idx);
        }
        printf("\n");
    }

    return 0;
}