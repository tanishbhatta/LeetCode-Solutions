# 1752. Check if Array Is Sorted and Rotated

**Pattern:** single scan, counting "drops" (circular)
**Difficulty:** Easy · **Language:** C++

## Problem in one line

Return whether `nums` is a sorted (non-decreasing) array that was rotated some number of times, including zero.

## Brute force

Try every rotation (n of them) and check whether it's sorted (O(n) each): O(n²).

## Key observation

Call a **drop** any place where `nums[i] > nums[i + 1]`. Read the array as a **circle**, so the last element is followed by the first.

- A sorted array going around the circle has **one** drop at most: the wrap from the biggest back to the smallest. (Zero if all values are equal.)
- Rotating doesn't add or remove drops. It only changes where the circle is "cut".
- So: valid **if and only if** the circle has **at most one** drop.

## Code

```cpp
class Solution {
public:
    bool check(vector<int>& nums) {
        int count = 0;
        for (size_t i=0; i < nums.size(); i++){
            if (nums.at(i) > nums.at((i+1)%nums.size())) count++;
        };
        return count <=1;
    };
};
```

- `(i + 1) % nums.size()` makes the last index compare with index 0, with no special case.
- `.at()` checks bounds and throws if wrong; `[]` would be undefined behavior. Slightly slower, safer.
- `size_t` matches the type of `nums.size()`, so there's no signed/unsigned comparison warning.

## Trace

`[3, 4, 5, 1, 2]`

| pair | drop? |
|---|---|
| 3 → 4 | no |
| 4 → 5 | no |
| 5 → 1 | **yes** |
| 1 → 2 | no |
| 2 → 3 (wrap) | no |

1 drop → `true`.

`[2, 1, 3, 4]`: drops at 2 → 1 and 4 → 2 (wrap) → 2 drops → `false`.

## Complexity

- **Time:** O(n). One pass.
- **Space:** O(1). One counter.

## Edge cases

| Case | Input | Result |
|---|---|---|
| Not rotated | `[1, 2, 3]` | `true` (only the wrap 3 → 1 drops) |
| All equal | `[1, 1, 1]` | `true` (0 drops) |
| Single element | `[1]` | `true` (compares with itself) |
| Two elements, descending | `[2, 1]` | `true` (rotation of `[1, 2]`) |
| Duplicates across the cut | `[2, 1, 2]` | `true`: drop at 2 → 1 only (wrap 2 → 2 isn't a drop) |

## Transfer

- **33. Search in Rotated Sorted Array:** binary search that uses the single drop point.
- **153. Find Minimum in Rotated Sorted Array:** the minimum sits right after the drop.

## Key learning

Treat a rotated array as a **circle** and count the breaks in order. `% n` turns "compare with the next element" into a circular check with no special case.
