class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int length = nums.size();
        vector<long long> prefixSum(length + 1);
        prefixSum[0] = 0;
        for (int index = 0; index < length; index++) {
            prefixSum[index + 1] = prefixSum[index] + nums[index];
        }
        // 先算「取全部元素」这一档：后半段为空，差值等于整段平均值
        long long bestDiff = prefixSum[length] / length;
        int answer = length - 1;
        // 从右往左扫；用 <= 保证相同差值时留下更小的下标
        for (int index = length - 1; index > 0; index--) {
            if (abs(prefixSum[index] / index -
                    (prefixSum[length] - prefixSum[index]) / (length - index)) <= bestDiff) {
                bestDiff = abs(prefixSum[index] / index -
                               (prefixSum[length] - prefixSum[index]) / (length - index));
                answer = index - 1;
            }
        }
        return answer;
    }
};
