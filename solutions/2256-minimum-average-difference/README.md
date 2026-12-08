# 2256. Minimum Average Difference

- Difficulty: Medium
- Topics: Array, Prefix Sum
- Language: C++
- 题目链接: https://leetcode.cn/problems/minimum-average-difference/

## 题目

对数组的每个下标 `i`，取左段 `nums[0..i]` 和右段 `nums[i+1..n-1]`，分别求平均值（整数除法向下取整），两者之差的绝对值记为 `diff(i)`。返回 `diff(i)` 最小的下标；如果有多个，返回**下标最小**的那个。右段为空时，把它的平均值当作 `0`。

## 我的思路

- **核心思想**：前缀和。预处理出 `prefixSum`，之后任意一段的和都是两次减法，每求一个 `i` 的平均值只要 `O(1)`。
- **起点**：先算下标 `n-1` 这一档（右段为空，差值就是整段的平均值），把它当作当前最优。
- **扫描方向**：从右往左扫，用 `diff <= bestDiff` 更新。因为「相等时取更小下标」，倒着扫时后遇到的必定下标更小，配合 `<=` 天然把答案压到最小下标，不需要额外比较。

## 代码

```cpp
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int length = nums.size();
        vector<long long> prefixSum(length + 1);
        prefixSum[0] = 0;
        for (int index = 0; index < length; index++) {
            prefixSum[index + 1] = prefixSum[index] + nums[index];
        }
        // 先算「取全部元素」这一档：后半段为空，差值等于整段平均值
        long long bestDiff = prefixSum[length] / length;
        int answer = length - 1;
        // 从右往左扫；用 <= 保证相同差值时留下更小的下标
        for (int index = length - 1; index > 0; index--) {
            if (abs(prefixSum[index] / index -
                    (prefixSum[length] - prefixSum[index]) / (length - index)) <= bestDiff) {
                bestDiff = abs(prefixSum[index] / index -
                               (prefixSum[length] - prefixSum[index]) / (length - index));
                answer = index - 1;
            }
        }
        return answer;
    }
};
```

## 代码分析

- 正确性：力扣站内 Accepted（提交 `763176969`）。另外本地用「逐下标直接按定义算」的暴力解对拍了样例加 **20,000 组随机数组**（长度 1–12，值域 0–49），结果全部一致。
- 关键实现：`prefixSum` 用 `long long`，`10^5` 个 `10^5` 量级的数累加恰好卡在 `int` 上界附近，用 `int` 会溢出。
- 平局处理：`<=` 而不是 `<`。倒序扫描时 `<=` 会把答案不断推向更小的下标，正好满足题目「多个时取最小」。
- 潜在 Bug：`index - 1` 这个映射容易写错——循环变量 `index` 是**前缀长度**，对应答案是 `index - 1`；初始那一档前缀长度是 `length`，答案是 `length - 1`。
- 可以改进的地方：`abs(...)` 这段算了两遍，可以提取成变量，但会改变 token 结构、与仓库「只许改格式和命名」的规范冲突，所以保持原样。

## 复杂度

- 时间复杂度：`O(n)`，预处理一次、扫描一次。
- 空间复杂度：`O(n)`，前缀和数组。

## 易错点

- **整数除法向下取整**：`prefixSum[index] / index` 是整除，不要用浮点，否则边界判定会错。
- **右段为空的处理**：`index == length` 这一档没有右段，平均值按 0 算，代码里单独初始化，别在循环里漏掉。
- **溢出**：`pre` 必须 `long long`。
- **答案映射**：前缀长度 `index` ↔ 答案下标 `index - 1`，容易差一位。

## 总结

- 「分段求平均再比较」的题，前缀和是标准解法，把每次求和的 `O(n)` 降到 `O(1)`。
- 倒序扫描 + `<=` 是处理「平局取更小下标」的常用技巧，比正向扫描再单独比较更省事。

## 复盘

- 这题我一开始往前扫，平局时还要额外判断谁的 `i` 更小；改成倒着扫以后，`<=` 一个符号就解决了。
- 整数溢出的问题要早想到：`n × max(nums)` 就是上界，超过 `2^31-1` 就该上 `long long`。
