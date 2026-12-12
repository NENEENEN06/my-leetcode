# 3732. Maximum Product of Three Elements After One Replacement

- Difficulty: Medium
- Topics: Greedy, Array, Math, Sorting
- 题目链接: https://leetcode.cn/problems/maximum-product-of-three-elements-after-one-replacement/

## 题目

给定整数数组 `nums`，必须将恰好一个元素替换为 `[-100000, 100000]` 内的一个整数，再从三个不同下标取值，求最大乘积。数组至少有三个元素，原元素也都在这个范围内。

## 我的思路

保留绝对值最大的两个原元素，把第三个位置替换为 `100000` 或 `-100000`，让最终乘积非负。代码意图是用一次扫描维护两个最大的绝对值，不必排序。

## 代码

取自力扣提交 `763577344`（Accepted）。仅调整格式和局部变量名，保留原实现行为与缺陷。

```cpp
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long maxAbs;
        long long secondMaxAbs;
        for (auto& value : nums) {
            if (abs(value) > maxAbs) {
                secondMaxAbs = maxAbs;
                maxAbs = abs(value);
            } else if (abs(value) > secondMaxAbs) {
                secondMaxAbs = abs(value);
            }
        }
        maxAbs *= secondMaxAbs * 1e5;
        return maxAbs;
    }
};
```

## 代码分析

设 `A`、`B` 是两个不同下标上的最大、次大绝对值，`M = 100000`。对任意选择的三个下标，如果选中了替换位置，它的绝对值至多为 `M`，另两个原值的绝对值乘积至多为 `A * B`；如果没有选中替换位置，任选其中两个原值应用同一个界，剩下的原值绝对值也至多为 `M`。因此两种情况下乘积都不超过 `A * B * M`。

数组长度至少为 3，所以可替换这两个下标之外的一个位置，不会破坏所保留的极值。两数同号时替换为 `M`，异号时替换为 `-M`，即可达到上界。全负数时，两负相乘为正，应替换为 `M`。含零时，只要有至少两个非零原元素，就能保留它们得到正积；否则 `B = 0`，任何方案都无法得到正积，而选择包含零的位置可得到 0。

若两个跟踪变量从零开始，扫描的不变量是：它们分别是已扫描绝对值的第一、第二大值（不足两个用零补位）。遇到新的最大值，旧最大值降为次大；否则只在当前值超过次大时更新次大。重复最大值可以来自不同下标，不应去重。**但原提交未初始化 `maxAbs` 与 `secondMaxAbs`，扫描会读取未初始化的值，属于 C++17 未定义行为。上述证明针对算法意图，不代表归档实现可靠。**

## 复杂度

- 时间复杂度：`O(n)`，扫描数组一次。
- 额外空间复杂度：`O(1)`，只维护两个候选值。

## 易错点

- 选的是绝对值最大的两个下标，不是数值最大的两个；也不能替换掉这两个位置中的一个来构造上界。
- 最大乘积可达 `10^15`，超过 32 位 `int`；应使用 `long long` 保存结果，并从乘法开始避免 32 位整数溢出。原提交返回 `long long`，但保留了 `1e5`，实际连乘含 `double` 运算，并非全程整数乘法。
- 判题 Accepted、重排校验和语法检查都不能排除未初始化读取；此处按原提交归档，未改逻辑。

## 总结

先用绝对值给三数乘积定出上界，再利用第三个下标自由选择替换值的符号，构造恰好达到上界的方案。
