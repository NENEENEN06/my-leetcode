# 2301. Match Substring After Replacement

- Difficulty: Hard
- Topics: Array, Hash Table, String, String Matching
- Language: C++
- 题目链接: https://leetcode.cn/problems/match-substring-after-replacement/

## 题目

判断能否让模式串 `sub` 变成 `s` 的一个连续子串。`mappings` 中每条规则都是从旧字符到新字符的单向替换；`sub` 的每个位置可以保留原字符，也可以按规则替换一次。

## 我的思路

不生成替换后的整串。我用 `allowedCharacters[j]` 记录 `sub` 第 `j` 位能变成的所有字符：先放入原字符，再遍历规则，加入能从原字符直接替换得到的字符。接着枚举 `s` 中所有等长窗口，逐位查集合；遇到第一处不匹配就换下一个窗口，整窗都匹配则返回 `true`。

## 代码

取自力扣提交 `763260014`（2026-12-09 14:39，Accepted，830 ms / 141.8 MB），仅调整排版和局部变量名。

```cpp
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int patternLength = sub.size();
        int textLength = s.size();
        vector<unordered_set<char>> allowedCharacters(patternLength);
        for (int i = 0; i < patternLength; i++) {
            allowedCharacters[i].insert(sub[i]);
        }
        for (int i = 0; i < patternLength; i++) {
            for (auto& replacementRule : mappings) {
                if (replacementRule[0] == sub[i]) {
                    allowedCharacters[i].insert(replacementRule[1]);
                }
            }
        }
        for (int i = 0; i <= textLength - patternLength; i++) {
            bool windowMatches = true;
            for (int j = 0; j < patternLength; j++) {
                if (allowedCharacters[j].find(s[i + j]) == allowedCharacters[j].end()) {
                    windowMatches = false;
                    break;
                }
            }
            if (windowMatches) {
                return true;
            }
        }
        return false;
    }
};
```

## 代码分析

- **单个位置的判定是充要的。** 集合包含且仅包含两类结果：保留原字符，或应用一条以原字符为起点的规则。查表不会把规则倒用，也不会把两条规则串起来。
- **整个窗口的判定也是充要的。** 若窗口每一位都在对应集合中，就可以为每一位独立选「不换」或一次直接替换，得到该窗口；反过来，任何合法操作得到的窗口，每一位都必然在对应集合中。题目没有跨位置的替换次数总预算，同一规则可在不同位置重复使用。
- **窗口边界。** 起点从 `0` 到 `textLength - patternLength`，包含最后一个合法起点。最大访问下标是 `textLength - 1`。两串等长时只检查起点 `0`；规则为空时，各集合仍含原字符，等价于精确子串匹配。

## 复杂度

设 `n = sub.size()`、`m = s.size()`、`r = mappings.size()`，`σ` 是字符集大小（题内为 62）。

- 时间：按哈希操作的平均复杂度计，初始化与预处理为 `O(n + nr)`，扫描窗口最多检查 `(m - n + 1)n` 个位置，总计 `O(n + nr + (m - n + 1)n)`。实际遇到首个失配即跳过该窗口。
- 辅助空间：字符集合和容器共 `O(n · min(σ, r + 1))`，不计输入。若计入按值传参可能产生的字符串副本，再加 `O(m + n)`。

## 易错点

- `a → b` 不代表 `b → a`；`a → b` 和 `b → c` 也不代表 `a → c`。
- 同一字符在 `sub` 的不同位置可以作不同选择，不能把替换理解为全局字符替换。
- 枚举的是连续窗口，末尾窗口也要检查；即使原字符有可用替换，也不能漏掉「保持原样」。

## 总结

这题只问是否存在一个合法窗口，不需要构造所有可能的字符串。各位置的选择互不约束，因此可以把组合枚举改成对候选窗口做逐位判定。

## 复盘

1. **14:14，`763256187`，Memory Limit Exceeded。** `vector<string>` 初始保存原串；处理每个位置时，保留旧候选，并复制每个已有候选来生成替换分支。直到全部生成后才调用 `s.find`。各位置的分支数相乘，哪怕每位只有「保留 / 替换」两种选择，也可能累积 `2^n` 个长度为 `n` 的字符串。
2. **14:16，`763256486`，Memory Limit Exceeded。** 这次先查原串，且每生成一个候选就调用 `s.find`。这样可以在命中时提前返回，但未命中的候选仍会留在 `vector<string>` 中参与后续扩展。不命中时，候选存储的组合爆炸没有消失。
3. **14:26，`763257953`，Time Limit Exceeded。** 用 `unordered_set<string>` 去重，但每个位置仍先整份复制当前集合，再为快照里的每个候选扫描映射；每个命中的映射还要复制字符串、调用 `s.find`，未命中再尝试哈希插入。去重无法消掉彼此不同的替换组合，而且本版在插入去重前就执行了搜索；这些开销都能从代码中看出，不能把超时单独归因于某一条语句。
4. **14:39，`763260014`，Accepted。** 改为按位置保存单个字符的可选集合，直接检查原串的等长窗口，不再生成或保存替换后的整串，也不再为每个替换组合调用 `s.find`。
