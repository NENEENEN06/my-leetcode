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
