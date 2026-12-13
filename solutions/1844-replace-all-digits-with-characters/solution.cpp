class Solution {
public:
    string replaceDigits(string s) {
        for (int digitIndex = 1; digitIndex < s.size(); digitIndex += 2) {
            s[digitIndex] = s[digitIndex - 1] + s[digitIndex] - '0';
        }
        return s;
    }
};
