// 3545. Minimum Deletions for At Most K Distinct Characters
// 统计每个字母出现次数，删除频次最小的若干种字符代价最低。
class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> counts(26, 0);
        int ans = 0;
        // 统计每个小写字母的出现频次
        for (auto &ch : s) {
            counts[ch - 'a']++;
        }
        sort(counts.begin(), counts.end());
        // 需要删掉 26-k 种字符；未出现的字母频次为 0，排在最前面不影响总和
        for (int i = 0; i < 26 - k; i++) {
            ans += counts[i];
        }
        return ans;
    }
};
