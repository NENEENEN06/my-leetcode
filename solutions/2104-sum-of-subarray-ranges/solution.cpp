class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        nums.push_back(INT_MAX);    // 末尾哨兵：最大的一发，保证最后一趟能把栈清空
        int n = nums.size();
        long long maxSum = 0;    // 所有子数组最大值之和
        long long minSum = 0;    // 所有子数组最小值之和
        stack<int> st;
        st.push(-1);    // 栈底哨兵：省去判空，L 取到 -1 说明左侧没有边界
        for (int i = 0; i < n; i++) {
            int R = i;
            int L;
            int mid;
            while (st.top() != -1 && nums[i] > nums[st.top()]) {
                mid = st.top();
                st.pop();
                L = st.top();
                maxSum += 1LL * (mid - L) * nums[mid] * (R - mid);
            }
            st.push(i);
        }
        while (st.top() != -1) {
            st.pop();    // 只弹出末尾哨兵下标，把栈清回只剩 -1
        }
        nums[n - 1] = INT_MIN;    // 哨兵换成最小的一发，同样用于清栈
        for (int i = 0; i < n; i++) {
            int R = i;
            int L;
            int mid;
            while (st.top() != -1 && nums[i] < nums[st.top()]) {
                mid = st.top();
                st.pop();
                L = st.top();
                minSum += 1LL * (mid - L) * nums[mid] * (R - mid);
            }
            st.push(i);
        }
        return maxSum - minSum;
    }
};
