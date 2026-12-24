// Idea: walk once, keep the lowest price so far, and check the profit of selling today.
// Mistake: tried two pointers from both ends, but no pointer move was safe.
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int minBuy { prices[0] };
        int maxPf {};

        for (int i = 0; i < static_cast<int>(prices.size()); ++i){
            if (prices[i] < minBuy) minBuy = prices[i];
            if (prices[i] - minBuy > maxPf) maxPf = prices[i] - minBuy;
        }

        return maxPf;
    }
};
