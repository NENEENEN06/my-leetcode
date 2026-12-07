class Solution {
public:
    int minimumBuckets(string hamsters) {
        int length = hamsters.size();
        int buckets = 0;
        for (int index = 0; index < length; index++) {
            if (hamsters[index] == 'H') {
                // 左边放不了桶（边界或被占），右边又是边界或仓鼠 → 无解
                if ((index == 0 || hamsters[index - 1] == '#') &&
                    (index == length - 1 || hamsters[index + 1] == 'H')) {
                    return -1;
                } else if (index + 1 < length && hamsters[index + 1] == '.') {
                    // 桶放在右侧，能顺带喂到再右边那只，把它标记为已解决
                    if (index + 2 < length && hamsters[index + 2] == 'H') {
                        hamsters[index + 2] = '#';
                    }
                }
                hamsters[index] = '#';
                buckets++;
            }
        }
        return buckets;
    }
};
