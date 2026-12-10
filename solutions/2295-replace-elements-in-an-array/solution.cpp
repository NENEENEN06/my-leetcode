class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        vector<int> result = nums;
        int elementCount = nums.size();
        // 值 -> 该值当前出现的所有下标，替换时整份搬走并清空旧的
        unordered_map<int, vector<int>> positionsOfValue;
        for (int i = 0; i < elementCount; i++) {
            positionsOfValue[nums[i]].push_back(i);
        }
        for (auto& operation : operations) {
            int oldNum = operation[0];
            int newNum = operation[1];
            // 一次替换要改掉所有当前等于 oldNum 的位置
            for (auto& pos : positionsOfValue[oldNum]) {
                result[pos] = newNum;
            }
            positionsOfValue[newNum] = positionsOfValue[oldNum];
            positionsOfValue[oldNum].clear();
        }
        return result;
    }
};
