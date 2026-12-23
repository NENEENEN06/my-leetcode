// 2262. Total Appeal of A String
// 按字符拆贡献：遍历右端点 i，lastPos 存「上次出现下标 + 1」，没出现过默认 0 等价于 last = -1。
class Solution {
public:
    long long appealSum(string s) {
        int n = s.size();
        long long ans = 0;
        unordered_map<char, int> lastPos;
        for (int i = 0; i < n; i++) {
            // 左端点 last + 1 .. i 共 i - last 种，右端点 i .. n - 1 共 n - i 种
            ans += 1LL * (i - lastPos[s[i]] + 1) * (n - i);
            lastPos[s[i]] = i + 1;
        }
        return ans;
    }
};
