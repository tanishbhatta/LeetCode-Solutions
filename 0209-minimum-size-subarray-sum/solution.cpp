// Idea: each number enters on the right; while the sum is big enough, save the length and drop from the left.
// Mistake: stopped the loop when the last number entered, so the last window was never shrunk.
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int n = static_cast<int>(nums.size()),
        sum{}, len{}, min{n}, left{};
        bool reachesTarget{};
        for (int i = 0; i < n; ++i){
            sum += nums[i];
            len++;
            while (sum >= target){
                reachesTarget = true;
                if (len < min) min = len;
                sum -= nums[left];
                len--;
                left++;
            }
        }
        if (!reachesTarget) return 0;
        return min;
    }
};
