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
