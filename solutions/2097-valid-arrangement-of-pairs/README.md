# 2097. Valid Arrangement of Pairs

- Difficulty: Hard
- Topics: Graph Theory, Eulerian Path, Depth-First Search
- Language: C++
- 题目链接: https://leetcode.cn/problems/valid-arrangement-of-pairs/
- 代码来源：[力扣 Accepted 提交 #762873987](https://leetcode.cn/submissions/detail/762873987/)，2026-12-06 14:42:33（UTC+08:00），C++，400 ms，277.9 MB。

## 题目

给定非空的有向边列表 `pairs`，把每条边恰好使用一次，使前一条边的终点等于后一条边的起点。返回任意一种合法排列，题目保证有解。

## 我的思路

把 `[u, v]` 看成有向边 `u → v`。用 `outgoingEdges` 保存每个点尚未使用的出边，用 `inDegree` 统计入度。优先从出度比入度大 1 的点开始；若没有这样的点，就用第一条边的起点。

用显式栈实现 Hierholzer：有未用出边就从邻接表尾部取走一条并压入终点；没有出边就弹出当前点，记录把它压入栈的那条边。最后反转记录。

## 代码

```cpp
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> outgoingEdges;
        unordered_map<int, int> inDegree;
        for (auto& edge : pairs) {
            outgoingEdges[edge[0]].push_back(edge[1]);
            ++inDegree[edge[1]];
        }

        int startNode = pairs[0][0];
        for (auto& [node, neighbors] : outgoingEdges) {
            if (int(neighbors.size()) - inDegree[node] == 1) {
                startNode = node;
                break;
            }
        }

        vector<int> nodeStack;
        nodeStack.reserve(pairs.size() + 1);
        nodeStack.push_back(startNode);

        vector<vector<int>> arrangement;
        arrangement.reserve(pairs.size());

        while (!nodeStack.empty()) {
            int currentNode = nodeStack.back();
            auto& neighbors = outgoingEdges[currentNode];

            if (!neighbors.empty()) {
                int nextNode = neighbors.back();
                neighbors.pop_back();
                nodeStack.push_back(nextNode);
            } else {
                nodeStack.pop_back();
                if (!nodeStack.empty()) {
                    arrangement.push_back({nodeStack.back(), currentNode});
                }
            }
        }

        reverse(arrangement.begin(), arrangement.end());
        return arrangement;
    }
};
```

## 代码分析

- **起点为何正确**：除起终点外，每次到达都与一次离开配对。若起终点不同，起点必然是唯一出度比入度多 1 的点，它一定有出边，因此扫描邻接表不会漏掉它。若所有点出入度相等，在题目保证有解的前提下，欧拉回路从任一有出边的点开始都成立。
- **为何能拼成一条路径**：从正确的起点一直沿未用边走到走不动，度数配对保证这第一段只能停在合法终点（回路则回到起点）。删去这段后，剩余图在每个点仍然出入度相等。回退遇到还有出边的点时，从该点沿未用边走的下一段只能回到同一点，因此可以把这一圈插在该点，不会破坏前后边的衔接。代码先弹出路径后缀，再处理该点的剩余边，最后才记录该点的入栈边；反转后正好是「前缀 → 新圈 → 后缀」。
- **为何全用且不重复**：每次压栈前就从邻接表删除该边，所以不会重复；除初始栈帧外，每个栈帧弹出时恰好记录其入栈边。若结束时仍有未用边，题目保证所有有边的点在同一弱连通分量，因此未用边中会有一条与已访问点相接；剩余图出入度相等，该点必有未用出边，这与该点最后一次弹栈前已经检查无出边矛盾。
- **适用边界**：题目保证非空且存在合法排列，代码不额外校验无解或非连通输入。只有一条边时，终点弹出时记录这条边，起点最后弹出时栈已空，不会加上假边。

## 复杂度

- 时间：平均 `O(E + V)`，其中 `E` 为边数、`V` 为出现过的点数。哈希操作平均 `O(1)`；每条边被取出、记录各一次，最终反转也只扫描一次。
- 空间：`O(E + V)`，包括邻接表、入度表、最多 `E + 1` 个元素的栈和答案。

## 易错点

- 有开放路径时不能任意选起点；度差必须是「出度减入度等于 1」。
- 邻接表要按引用修改，不能从副本删边。弹出初始栈帧时不记录边；记录顺序最后要反转。

## 总结

用度差确定起点，用回退顺序把走过的环插入路径，而不是按第一次走边的顺序直接输出。

## 复盘

三次超时后，最终通过的版本使用哈希邻接表、显式栈和尾部删边。下次看到「每条边恰好用一次」时，先考虑欧拉路径，再检查删边代价和最坏栈深。
