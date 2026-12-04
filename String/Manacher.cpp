#include<bits/stdc++.h>
using namespace std;
const int N = 2e7 + 3e6;
char in[N],s[N];
int lth;
int p[N];   // 记录了以每个点为中心，在统一串下的最大含端点回文串半径

void Manacher(){
    int maxR = 0;   // maxR:当前找到的回文串中右端点最右的那个右端点
    int pos = 0;    // pos:对应回文串的中心位置
    for (int i = 1; i < 2*lth;i++){
        p[i] = (i < maxR) ? min(maxR - i, p[2*pos - i]) : 1;
        while(i-p[i]>=0 && s[i-p[i]]==s[i+p[i]]) p[i]++;
        if (i + p[i] > maxR){
            maxR = i + p[i];
            pos = i;
        }
    }
}

int main(){
    cin >> in;
    lth = strlen(in);
    for (int i = 0; i < lth;i++){
        s[2 * i] = '#';
        s[2 * i + 1] = in[i];
    }
    s[2 * lth] = '#';

    Manacher();

    int maxAns = -N;
    for (int i = 1; i < 2*lth;i++){
        maxAns = max(maxAns, p[i] - 1); // 调用的时候要使用p[i]-1
    }
    printf("%d\n", maxAns);

    return 0;
}