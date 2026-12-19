#include <iostream>
#include <tuple>
#include <vector>

std::tuple<int, int> getTwoSum(const std::vector<int>& items, int target){
    int size = static_cast<int>(items.size()),
    left = 0,
    right = size - 1;
    std::tuple<int, int> twoSumInd{};

    while (left < right){
        int sum = items[left] + items[right];
        if (sum == target){
            twoSumInd = {left+1, right+1};
            break;
        }
        if (sum > target){
            right--;
        }
        else if (sum < target){
            left++;
        }
    }
    
    return twoSumInd;
}

int main() {
    int n{}, targ{};
    std::cin >> n >> targ;
    std::vector<int> getItems{};

    for (int i = 0; i < n; ++i){
        int item{};
        std::cin >> item;
        getItems.push_back(item);
    }

    auto [first, second] = getTwoSum(getItems, targ);
    std::cout << first << " " << second;
    return 0;
}
