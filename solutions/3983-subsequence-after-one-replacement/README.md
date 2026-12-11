# 3983. Subsequence After One Replacement

- Difficulty: Medium
- Topics: Two Pointers, String
- Language: C++
- 题目链接: https://leetcode.cn/problems/subsequence-after-one-replacement/

## 题目

给定两个只含小写英文字母的字符串 `s` 和 `t`。可以替换 `s` 中至多一个字符，判断操作后的 `s` 能否按原有顺序匹配到 `t` 中。替换不会改变 `s` 的长度。

## 我的思路

从左到右扫描 `t`，用两个指针记录 `s` 的已匹配前缀长度：`exactMatched` 表示不替换时的最长匹配，`flexibleMatched` 表示至多替换一次时的最长匹配。每读一个字符，要么沿已有的匹配继续走，要么从未替换的状态出发，把当前字符用作替换位置。这样不用先选定在哪一位替换。

## 代码

取自力扣 Accepted 提交 `763552952`，只调整局部变量命名和格式。

```cpp
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int sourceLength = s.size();
        int targetLength = t.size();
        int exactMatched = 0;
        int flexibleMatched = 0;
        for (int targetIndex = 0; targetIndex < targetLength; targetIndex++) {
            if (t[targetIndex] != s[flexibleMatched]) {
                flexibleMatched = max(flexibleMatched, exactMatched + 1);
            } else {
                flexibleMatched++;
            }
            if (t[targetIndex] == s[exactMatched]) {
                exactMatched++;
            }
            if (exactMatched == sourceLength || flexibleMatched == sourceLength) {
                return true;
            }
        }
        return false;
    }
};
```

## 代码分析

- **状态不变量。** 处理 `t` 的一个前缀后，两个指针分别等于两种预算下可匹配的最长 `s` 前缀长度，因此 `flexibleMatched >= exactMatched`。初始时还没读任何字符，两者都为 0。
- **为什么转移正确。** 对当前字符，没有替换的状态只在它等于下一个待匹配字符时加一。至多替换一次的状态可以跳过当前字符，或在字符相等时继续匹配，或用一次替换把此前不替换的最长匹配延伸一位。若当前字符等于 `s[flexibleMatched]`，延伸到 `flexibleMatched + 1` 已经不小于替换候选 `exactMatched + 1`。若不相等，任何较短前缀即使精确延伸一位也不会超过原来的 `flexibleMatched`，所以只需在原值和 `exactMatched + 1` 中取较大值。每个候选都能实际匹配，且覆盖了当前字符不用、精确使用或用于替换这三种可能。
- **替换位置与分段。** 若在 `s` 的第 `i` 位替换，匹配就分成三段：先在 `t` 的更早位置精确匹配 `s[0..i-1]`，再用当前的 `t` 字符承接第 `i` 位，最后在更晚的位置精确匹配剩余后缀。`exactMatched + 1` 对应从第一段跨过替换位置，之后在 `flexibleMatched` 状态里继续走。每个 `t` 位置都能成为这次跨越的候选；当较短的精确前缀也能在此替换时，其结果已被较长的合法前缀覆盖，因此不必保存所有候选。
- **边界。** 若 `s` 比 `t` 长，每轮两个指针都至多前进一位，扫描完也到不了 `s.size()`，自然返回 `false`，原实现没有额外的长度特判。若 `s` 本身就是 `t` 的子序列，精确匹配即可走完，零次替换也会返回 `true`。首位和末位也可替换，此时分别允许精确前缀或精确后缀为空。

## 复杂度

- 时间复杂度：最坏 `O(|t|)`，每个扫描位置只做常数次操作。
- 额外空间复杂度：`O(1)`，不计题面按值传入的字符串；若把从左值调用时产生的形参拷贝计入，则拷贝需要 `O(|s| + |t|)` 空间。

## 易错点

- 先更新 `flexibleMatched`，再更新 `exactMatched`。替换分支必须读取进入本轮前的精确长度，否则可能把 `t` 的同一个字符用两次。
- 指针走到 `s.size()` 后立即返回，避免下一轮访问越界。题目保证 `s` 非空。
- 不要把替换理解成跳过 `s` 的一个字符：被替换的位置仍需占用 `t` 的一个字符位置。

## 总结

用两个最长前缀分别保存零次替换和至多一次替换的进度，扫描 `t` 时同步推进；无需枚举替换下标，也无需回溯。
