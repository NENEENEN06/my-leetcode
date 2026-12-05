# 3561. Resulting String After Adjacent Removals

- Difficulty: Medium
- Topics: String, Stack, Simulation
- Language: C++
- 题目链接: https://leetcode.cn/problems/resulting-string-after-adjacent-removals/

## 题目

给定由小写英文字母组成的字符串 `s`，反复删除当前字符串中最靠左的一对相邻字符，前提是这两个字符在循环字母表中相邻，顺序不限。返回无法继续删除时的字符串。例如 `abc` 必须先删 `ab`，最后剩下 `c`。

## 我的思路

复制 `s` 到 `remaining`，用 `pairIndex` 从左往右检查相邻字符。不符合条件就继续向右；符合条件就用 `erase` 删除这一对，再从删除位置左侧一格继续检查，避免漏掉拼接后新出现的相邻对。

## 代码

来源：力扣中国 [Accepted 提交 762780387](https://leetcode.cn/submissions/detail/762780387/)（C++，1266 ms，51.1 MB）。仅调整格式、局部变量名与注释。

```cpp
class Solution {
public:
    string resultingString(string s) {
        string remaining = s;
        for (int pairIndex = 0; pairIndex + 1 < remaining.size(); pairIndex++) {
            if (abs(int(remaining[pairIndex] - remaining[pairIndex + 1])) % 24 == 1) {
                remaining.erase(pairIndex, 2);
                // for 自增后从删除位置左侧重新检查，且不低于 0。
                pairIndex = max(pairIndex - 2, -1);
            }
        }
        return remaining;
    }
};
```

## 代码分析

- **相邻判定**：小写字母的绝对字符差在 0 到 25 之间，模 24 等于 1 只可能来自差值 1 或 25，分别对应普通相邻字母和 `a`/`z`。绝对值让正反顺序用同一判定。
- **为什么总是删除最左的一对**：每轮开始时，起点小于 `pairIndex` 的相邻对都已知不可删。初始下标为 0，不变量自然成立；若当前对不可删，右移一格后仍成立。若当前对可删，它就是最左的可删对。删除后，起点早于 `pairIndex - 1` 的相邻对没有改变；拼接点位于原删除位置的左侧，新的可删对最早从 `max(0, pairIndex - 1)` 开始。代码先赋值 `max(pairIndex - 2, -1)`，经过 `for` 的自增后恰好回到这里，不变量得以保持。
- **结束与边界**：每次删除都缩短两个字符；没有删除的迭代向右推进，因此必然结束。循环条件保证能读取右邻居；结果为空、只剩一个字符，或已检查完最后一对时，循环退出。不变量保证此时再无可删对。若删的是最左对，就从下标 0 重新检查；若删的是尾部对且没有右邻居，循环条件会直接挡住越界访问。

## 复杂度

- 时间：最坏 `O(n²)`。字符对的扫描和有限回退总计 `O(n)`，但 `string::erase` 要移动右侧后缀；例如形如 `ababab...` 的输入会反复从开头删，每次搬移剩余后缀。
- 空间：`O(n)`，用于保存 `remaining`；不计输入与输出字符串时，其余状态为 `O(1)`。

## 易错点

- 不能任意选一对可删字符：`abc` 若先删 `bc`，会错误地得到 `a`。
- 删除后不能只继续向右：`adcb` 删 `dc` 后会在左侧拼出 `ab`，应继续删到空串。
- 别漏掉首尾绕环：`zadb` 先删 `za`，剩下不能继续删除的 `db`。

## 总结

直接模拟最左删除时，只需回到拼接点复查；更靠左的相邻关系没有改变，无须从头扫描。

## 复盘

这份 AC 解法的瓶颈是字符串搬移，而不是字符比较。再遇到这种删除后只有拼接处可能产生新匹配的问题，可以考虑用栈存已处理前缀，避免反复移动后缀。
