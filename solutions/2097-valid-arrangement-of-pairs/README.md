# 2097. Valid Arrangement of Pairs

- Difficulty: Hard
- Topics: Graph, Eulerian Path, Depth-First Search
- Language: C++
- 题目链接: https://leetcode.cn/problems/valid-arrangement-of-pairs/

## 题目

给定若干条有向边 `pairs[i] = [u, v]`，把它们排成一个序列，使相邻两条边首尾相接（前一条的 `v` 等于后一条的 `u`），返回任意一种合法排列。题目保证至少存在一种解。

## 我的思路

把每条 `pair` 看成有向边 `u → v`，要的就是一条**欧拉路径**：从某点出发，每条边恰好走一次。

三步走：

1. **建图并统计入度**：`graph[u]` 收集所有出边终点，`indegree[v]` 累加。
2. **找起点**：欧拉路径的起点满足「出度 = 入度 + 1」。扫一遍所有有出边的点，找到那个差 1 的点就作为起点；如果整张图每个点出入度都相等（存在欧拉回路），从任意一条边的起点出发都行。
3. **Hierholzer 迭代版走完全图**：沿边走，能走就压栈；走不通就出栈，并把「栈顶 → 当前点」这条边记进答案。走完后把答案反转。

## 代码

```cpp
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> indegree;
        for (auto& edge : pairs) {
            graph[edge[0]].push_back(edge[1]);
            ++indegree[edge[1]];
        }

        int start = pairs[0][0];
        for (auto& [node, adjacency] : graph) {
            if (int(adjacency.size()) - indegree[node] == 1) {
                start = node;
                break;
            }
        }

        vector<int> stack;
        stack.reserve(pairs.size() + 1);
        stack.push_back(start);

        vector<vector<int>> answer;
        answer.reserve(pairs.size());

        while (!stack.empty()) {
            int current = stack.back();
            auto& adjacency = graph[current];

            if (!adjacency.empty()) {
                int next = adjacency.back();
                adjacency.pop_back();
                stack.push_back(next);
            } else {
                stack.pop_back();
                if (!stack.empty()) {
                    answer.push_back({stack.back(), current});
                }
            }
        }

        reverse(answer.begin(), answer.end());
        return answer;
    }
};
```

## 代码分析

### 为什么这样能得到欧拉路径

Hierholzer 的核心是「**走不动了才记录边**」。一个点被弹出栈，说明它已经没有未走的出边；此时从它回到栈顶的那条边，必然是这条路径上最后才该出现的一段。所以出栈时记录的边是**逆序**的，最后整体 `reverse` 即可。

这样每条边只会被「走一次、记录一次」，路径合法性由「每条边都用过且首尾相接」自动保证。

### 为什么前三次 TLE（复杂度才是这题的坑）

前三次提交用的是 `map<int, vector<int>>` 加**递归** DFS，14:29、14:37、14:39 连续三次 TLE。两处开销叠加：

1. **`map` 每次插入/查找是 `O(log V)`**，`10^5` 条边就要多做十几万次树内比较；`unordered_map` 均摊 `O(1)`，常数低一个量级。
2. **递归深度可达 `10^5`**：Hierholzer 递归的层数等于路径长度，函数调用帧 + 引用捕获的 lambda 让每次调用都变重；除了慢，深递归还有爆栈风险。
3. **没有 `reserve`**：`stack` 和答案数组反复扩容拷贝，`10^5` 规模下这部分能吃掉可观时间。

改成迭代写法后，同样的算法直接通过。

### 关键实现细节

- `auto& adjacency = graph[current];` 取**引用**，`pop_back()` 直接作用在哈希表里那份 vector 上；如果漏写 `&`，每次都是拷贝，复杂度直接退化。
- 只在「栈非空」时记录边，避免最后多塞一条 `{start, start}` 之类的假边。
- 起点默认取 `pairs[0][0]`，适用于欧拉回路的情形；有唯一入度差时会被循环覆盖。

## 复杂度

- 时间复杂度：`O(E)`，`E` 为边数。每条边入栈一次、出栈一次，`pop_back` 均摊 `O(1)`；哈希表操作均摊 `O(1)`。
- 空间复杂度：`O(E + V)`：图结构存 `E` 条边，栈最多 `E + 1` 个点，答案 `E` 条边。

## 易错点

- **起点找错**：忘了「出度 - 入度 == 1」这个条件，随便挑起点，遇到欧拉路径（非回路）的情况会走不完所有边。
- **`auto&` 写成 `auto`**：本意是改原表，实际在改副本，边永远删不掉，直接死循环。
- **忘记反转**：Hierholzer 出栈顺序是逆序的，忘了 `reverse` 答案就整条倒过来。
- **递归爆栈**：`10^5` 规模的路径不要用递归。

## 总结

- 欧拉路径的判定只有两条：图弱连通 + 至多一个点出度比入度大 1（起点）、至多一个点入度比出度大 1（终点）。
- 复杂度不是「用了 Hierholzer 就是 `O(E)`」，而是**每一步操作都必须是 `O(1)` 均摊**：哈希表代替 `map`、只删尾部、避免深递归。

## 复盘

- 这题的算法我一开始就想对了，卡的是实现层的常数：`map` → `unordered_map`、递归 → 迭代，两处一改就过。
- 教训是**`10^5` 级别的图别用 `map`**，也尽量别用深度等于数据规模的递归。
