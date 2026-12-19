#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int size = static_cast<int>(numbers.size()),
        left = 0,
        right = size-1;
        vector<int> twoSumInd(2, 0);

        while (left < right){
            int curr_sum = numbers[left] + numbers[right];
            if (curr_sum == target){
                twoSumInd[0] = left+1;
                twoSumInd[1] = right+1;
                break;
            }
            if (curr_sum > target){
                right--;
            }
            else if (curr_sum < target){
                left++;
            }
        }
        return twoSumInd;
    }
};

int main() {
    Solution sol;
    
    vector<int> numbers = {2, 7, 11, 15};
    int target = 9;
    
    vector<int> result = sol.twoSum(numbers, target);
    
    // Print the result
    for (int index : result) {
        cout << index << " ";
    }
    cout << endl;
    
    return 0;
}
