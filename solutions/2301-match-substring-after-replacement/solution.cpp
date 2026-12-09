class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int patternLength = sub.size();
        int textLength = s.size();
        vector<unordered_set<char>> allowedCharacters(patternLength);
        for (int i = 0; i < patternLength; i++) {
            allowedCharacters[i].insert(sub[i]);
        }
        for (int i = 0; i < patternLength; i++) {
            for (auto& replacementRule : mappings) {
                if (replacementRule[0] == sub[i]) {
                    allowedCharacters[i].insert(replacementRule[1]);
                }
            }
        }
        for (int i = 0; i <= textLength - patternLength; i++) {
            bool windowMatches = true;
            for (int j = 0; j < patternLength; j++) {
                if (allowedCharacters[j].find(s[i + j]) == allowedCharacters[j].end()) {
                    windowMatches = false;
                    break;
                }
            }
            if (windowMatches) {
                return true;
            }
        }
        return false;
    }
};
