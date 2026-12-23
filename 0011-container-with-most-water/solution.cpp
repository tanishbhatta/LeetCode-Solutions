// Idea: start with the widest pair and always move the shorter line inward.
// Mistake: first multiplied height * height. Water = width * shorter line.
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxArea(vector<int>& height) {
        int left = 0, right = static_cast<int>(height.size()) - 1, maxWL{};
        while (left < right){
            int w = right - left, h{}, wl{};
            if (height[left] > height[right]){
                h = height[right];
                wl = w * h;
                right--;
            }
            else if (height[left] < height[right]){
                h = height[left];
                wl = w * h;
                left++;
            }
            else{
                h = height[left];
                wl = w * h;
                left++;
                right--;
            }
            if (wl > maxWL) maxWL = wl;
        }
        return maxWL;
    }
};
