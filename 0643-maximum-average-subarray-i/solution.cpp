// Idea: add the first k numbers once, then slide: add the number that enters, subtract the one that leaves.
// Mistake: compared each window with the previous one instead of the best so far.
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    double findMaxAverage(vector<int>& nums, int k) {
        int n { static_cast<int>(nums.size()) };
        double sum{};
        for (int i = 0; i < k; ++i){
            sum += nums[i];
        }
        double maxAvg { sum / k };

        for (int i = 0; i < n - k; ++i){
            sum = sum + nums[i + k] - nums[i];
            double avg = sum / k;
            if (avg > maxAvg) maxAvg = avg;
        }

        return maxAvg;
    }
};
