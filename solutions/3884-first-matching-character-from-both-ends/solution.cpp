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
