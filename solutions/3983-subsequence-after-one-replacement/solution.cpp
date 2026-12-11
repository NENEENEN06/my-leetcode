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
