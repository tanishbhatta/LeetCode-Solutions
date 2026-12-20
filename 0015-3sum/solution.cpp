#include <iostream>
#include <vector>
#include <algorithm>
#include <array>

int main() {
    int n{}; 
    std::cin >> n; // input n
    std::vector<int> getInt{};

    // get integers
    for (int i = 0; i < n; ++i){
        int intVal{};
        std::cin >> intVal;
        getInt.push_back(intVal);
    }

    // sort the inputted vector
    std::sort(getInt.begin(), getInt.end());

    // declare
    std::vector<std::array<int, 3>> finale{};
    int count{};
    
    for (int i = 0; i < n; ++i){
        if (i != 0 && getInt[i] == getInt[i-1]){
            continue;
        }
        int left = i + 1, right = n - 1, target = -getInt[i];
        while (left < right){
            int sum = getInt[left] + getInt[right];
            if (sum == target){
                finale.push_back({getInt[i], getInt[left], getInt[right]});
                count++;
                left++;
                right--;
                while (left < right && getInt[left] == getInt[left-1]){
                    left++;
                }
                while (left < right && getInt[right] == getInt[right+1]){
                    right--;
                }
            }
            if (sum > target){
                right--;
            }
            else if (sum < target){
                left++;
            }
        }
    }

    std::cout << count << "\n";
    for (int i = 0; i < static_cast<int>(finale.size()); ++i){
        std::sort(finale[i].begin(), finale[i].end());
        auto [fs, se, th] = finale[i];
        std::cout << fs << " " << se << " " << th << "\n";
    }

    return 0;
}
