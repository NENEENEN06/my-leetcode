# 2295. Replace Elements in an Array

- Difficulty: Medium
- Topics: Array, Hash Table, Simulation
- Language: C++
- 题目链接: https://leetcode.cn/problems/replace-elements-in-an-array/

## 题目

`nums` 里的数互不相同，`operations[i] = [oldNum, newNum]` 表示把当前数组中的**所有** `oldNum` 换成 `newNum`。题目保证每次操作时 `oldNum` 存在于数组中、`newNum` 不在数组中。返回执行完所有操作后的数组。

## 我的思路

按值维护下标，而不是每次操作都扫一遍整个数组。

先用哈希表 `positionsOfValue` 记下每个数当前出现的所有下标（初始每个数只有一个下标）。处理一次操作时，把 `oldNum` 那份下标列表里的位置全部改写成 `newNum`，然后把整份下标列表挪给 `newNum`、并把 `oldNum` 的列表清空。这样每次操作只需要碰「真正被改的那几个位置」，不用遍历 `n` 个元素。

## 代码

取自力扣提交 `763403904`（2026-12-10 16:12，Accepted，335 ms / 154.2 MB），仅调整排版和局部变量名。

```cpp
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        vector<int> result = nums;
        int elementCount = nums.size();
        // 值 -> 该值当前出现的所有下标，替换时整份搬走并清空旧的
        unordered_map<int, vector<int>> positionsOfValue;
        for (int i = 0; i < elementCount; i++) {
            positionsOfValue[nums[i]].push_back(i);
        }
        for (auto& operation : operations) {
            int oldNum = operation[0];
            int newNum = operation[1];
            // 一次替换要改掉所有当前等于 oldNum 的位置
            for (auto& pos : positionsOfValue[oldNum]) {
                result[pos] = newNum;
            }
            positionsOfValue[newNum] = positionsOfValue[oldNum];
            positionsOfValue[oldNum].clear();
        }
        return result;
    }
};
```

## 代码分析

- **下标表的不变量。** 任意时刻，`positionsOfValue[v]` 恰好等于「`result` 中所有值等于 `v` 的下标集合」。初始化时成立；一次操作把 `oldNum` 的每个位置都写成 `newNum`，于是这些位置都属于 `newNum`，再把下标列表整份转给 `newNum`、清空 `oldNum`，不变量继续成立。最终 `result` 就是答案。
- **为什么不用管 `oldNum` 已经空掉的情况。** 题面保证 `oldNum` 存在于当前数组，所以被遍历的列表非空。就算不成立，`unordered_map::operator[]` 会给缺失的键插入空列表，内层循环自然空转，不会越界。
- **为什么直接赋值 `positionsOfValue[newNum] = ...` 是安全的。** 题面保证本次操作的 `newNum` 不在当前数组中，说明它原本没有位置列表（至多是一个空列表），覆盖掉不丢信息。若这条保证被破坏、`newNum` 已经占着别的位置，这里就会把那些位置从表里抹掉——那才是这版代码唯一的隐患。
- **边界。** `n = 1` 时三个容器都只有一项，退化成逐个改写；操作链（`1 → 3`、`3 → 7`、`7 → 1`）靠「下标跟着值搬家」自动成立，不需要回溯历史；值域到 `10^9`，所以用哈希表而不是数组当桶。

## 复杂度

设 `n = nums.size()`、`m = operations.size()`。

- 时间：建表 `O(n)`；每次操作遍历并改写 `oldNum` 的下标列表，代价等于该值的出现次数，其余部分是常数次哈希操作。按题面保证每个值在当前数组里只出现一次，每次操作只碰一个下标，总计期望 `O(n + m)`。若放宽这条保证、允许一个值攒下多个位置（多次操作指向同一个目标值），某些操作就要改写更多下标，累计上界变成 `O(nm)`；本解法在这种情况下仍然正确，只是不再线性。
- 辅助空间：`O(n)`，用于 `result` 与下标表（每个下标在表中恰好存一份，换值只在表内搬家，不复制位置）。

## 易错点

- 换的是**所有**等于 `oldNum` 的位置，不是第一个匹配；写法上很容易只改一处。
- 换完之后旧值就彻底消失，后续操作里不会再出现以它为 `oldNum` 的需求——但如果真出现，必须能安全空转，而不是访问非法位置。
- 目标值可能在后面的操作里又成为 `oldNum`（例如 `1 → 3` 之后 `3 → 5`），下标表要跟着值一起搬，不能只更新 `result`。
- 值域是 `1e9`，别开 `vector<int>` 当「值 → 下标」的映射。

## 总结

这题的代价不在「改数组」，而在「找到要改的位置」。原数组互不相同、目标值又保证不在数组中，所以每个值在任何时刻至多对应一个位置；把「值 → 下标」做成哈希表，每次操作就是一次查表加一次赋值，顺带把值的搬家也记进表里，整题变成一次线性模拟。
