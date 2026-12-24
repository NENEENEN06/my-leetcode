class Solution {
public:
    int bulbSwitch(int n) {
        // 第 i 个灯泡被拨动「i 的约数个数」次，只有完全平方数的约数个数为奇数
        // 所以亮着的灯恰为完全平方数下标，个数 = floor(sqrt(n))
        return sqrt(n);
    }
};
