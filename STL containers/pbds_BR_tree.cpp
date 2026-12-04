#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

// 自定义比较器：先按数值升序，数值相同时按时间戳升序
struct cmp {
    bool operator()(const pair<int, int>& a, const pair<int, int>& b) const {
        if (a.first != b.first) return a.first < b.first;
        return a.second < b.second;
    }
};

// 定义 PBDS 红黑树
typedef tree<
    pair<int, int>,                 // Key 类型：pair<数值, 时间戳>
    null_type,                      // 无 Mapped 值（集合）
    cmp,                            // 自定义比较器
    rb_tree_tag,                    // 红黑树
    tree_order_statistics_node_update // 支持 order_of_key 和 find_by_order
> pbds;

int main() {
    int n;
    scanf("%d", &n);
    pbds t;
    int timer = 0; // 时间戳计数器，保证 pair 唯一

    while (n--) {
        int op, x;
        scanf("%d%d", &op, &x);

        if (op == 1) {
            // 1. 插入一个数 x
            t.insert({x, timer++});
        } 
        else if (op == 2) {
            // 2. 删除一个数 x（只删除一个）
            // 找到最小的 {x, -1}，它必为第一个 first == x 的元素
            auto it = t.lower_bound({x, -1});
            if (it != t.end() && it->first == x) {
                t.erase(it);
            }
        } 
        else if (op == 3) {
            // 3. 查询有多少个数比 x 小，并将答案加 1
            // order_of_key({x, -1}) 返回严格小于 {x, -1} 的元素个数
            // 由于 second 是递增的，{x, -1} 等价于所有 first < x 的元素
            int cnt = t.order_of_key({x, -1});
            printf("%d\n", cnt + 1);
        } 
        else if (op == 4) {
            // 4. 查询第 x 小的数（题目保证存在）
            // find_by_order(k) 返回第 k 小元素的迭代器（k 从 0 开始）
            auto it = t.find_by_order(x - 1);
            printf("%d\n", it->first);
        } 
        else if (op == 5) {
            // 5. 查询 x 的前驱（小于 x 且最大的数）
            // 定位到第一个 >= x 的位置，然后回退一步
            auto it = t.lower_bound({x, -1});
            if (it != t.begin()) {
                --it;
                printf("%d\n", it->first);
            }
        } 
        else if (op == 6) {
            // 6. 查询 x 的后继（大于 x 且最小的数）
            // 定位到第一个 > x 的位置
            auto it = t.upper_bound({x, INT_MAX});
            printf("%d\n", it->first); // 题目保证存在
        }
    }
    return 0;
}