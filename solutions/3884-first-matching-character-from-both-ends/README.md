# 3884. First Matching Character From Both Ends

- Difficulty: Easy
- Topics: Two Pointers, String
- Language: C++
- 题目链接: https://leetcode.cn/problems/first-matching-character-from-both-ends/

## 题目

给定长度为 `n` 的小写字母字符串 `s`（`1 <= n <= 100`），返回满足 `s[i] == s[n - i - 1]` 的最小下标 `i`。如果不存在，返回 `-1`。

## 我的思路

从左往右枚举下标，用 `length - index - 1` 直接算出对称位置。第一个匹配就是答案；镜像下标会重复比较同一对字符，所以不需要扫完整个字符串。

## 代码

来源：力扣 [Accepted C++ 提交 #762659270](https://leetcode.cn/submissions/detail/762659270/)（2026-12-04 12:56:55，UTC+8）。仅调整格式和局部变量名，保留题面签名 `firstMatchingIndex(string s)`。

```cpp
class Solution {
public:
    int firstMatchingIndex(string s) {
        int length = s.size();
        for (int index = 0; index <= length / 2; index++) {
            if (s[index] == s[length - index - 1]) {
                return index;
            }
        }
        return -1;
    }
};
```

## 代码分析

- **为什么返回的是最小下标：** 每次比较前，小于 `index` 的下标均已检查且不匹配，否则函数早已返回。因此第一次相等时，当前 `index` 就是最小答案。
- **为什么扫到一半就够：** 设镜像下标为 `j = length - 1 - index`。交换 `index` 和 `j` 不改变相等关系；若一个匹配位置在扫描范围之外，它的镜像一定在已扫描范围内且下标更小。因此循环没有找到匹配时，后半段也不可能提供答案。
- **边界：** 奇数长度时，`length / 2` 是中心下标，与自身比较必定匹配，单字符也因此返回 `0`。偶数长度 `2k` 时，若前 `k` 次都未匹配，`index = k` 只会把 `k - 1` 那一对反向再比较一次，不会影响结果。题目保证 `length >= 1`，所以 `length / 2 <= length - 1`，两侧访问均不越界。
- **本地对拍：** 使用反转字符串后逐位比较的全扫描作为参照，核对了长度 1 到 12 的全部二元字符串，以及题目样例和额外边界输入，共 8195 组，结果一致。

## 复杂度

- 时间复杂度：`O(n)`，最多比较 `floor(n / 2) + 1` 次，遇到匹配就提前返回。
- 额外空间复杂度：函数体只使用 `O(1)` 辅助空间；若计入传入 `string s` 时可能发生的字符串拷贝，则该拷贝占 `O(n)` 空间。

## 易错点

- 镜像下标是 `length - index - 1`，漏掉 `-1` 会让第一次访问越界。
- 不能漏掉奇数长度的中心位置，即使它是和自己比较也算匹配。

## 总结

用镜像公式定位另一端，再按下标递增检查；镜像对称性保证可以只查前半段和中心。

## 复盘

检查这种半程扫描时，分别用 `"abc"` 验证仅中心匹配，用 `"abcdab"` 验证偶数长度无匹配，再用 `"a"` 验证最短边界。
