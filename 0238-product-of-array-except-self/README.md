# 238. Product of Array Except Self

**Pattern:** prefix and suffix products
**Difficulty:** Medium · **Language:** Python

## Problem in one line

Return an array where `answer[i]` is the product of every element **except** `nums[i]`, in O(n), **without division**.

## Brute force

For each `i`, multiply all other elements: O(n²).
Multiplying everything and dividing by `nums[i]` is O(n) but is banned, and breaks when there's a zero.

## Key observation

The product of everything except `i` is:

> (product of everything **left** of `i`) × (product of everything **right** of `i`)

Both can be built in one pass each.

## Approach

1. Fill `answer` with 1s.
2. **Left pass:** `left_checkpoint` holds the product of everything before `i`. Store it in `answer[i]`, then multiply in `nums[i]`.
3. **Right pass** (backwards): `right_checkpoint` holds the product of everything after `j`. Multiply it into `answer[j]`, then multiply in `nums[j]`.

## Why it works (invariant)

> At step `i` of the left pass, `left_checkpoint` = product of `nums[0..i-1]`.

The order matters: store **first**, then multiply. That's what keeps `nums[i]` itself out of `answer[i]`. The right pass has the same invariant from the other side.

## Code

```python
class Solution(object):
    def productExceptSelf(self, nums):
        length = len(nums)
        answer = [1] * length

        left_checkpoint = 1
        for i in range(length):
            answer[i] = left_checkpoint
            left_checkpoint *= nums[i]

        right_checkpoint = 1
        for j in range(length-1, -1, -1):
            answer[j] *= right_checkpoint
            right_checkpoint *= nums[j]

        return answer
```

## Trace

`nums = [1, 2, 3, 4]`

| pass | i | checkpoint before | answer after |
|---|---|---|---|
| left | 0 | 1 | [1, 1, 1, 1] |
| left | 1 | 1 | [1, 1, 1, 1] |
| left | 2 | 2 | [1, 1, 2, 1] |
| left | 3 | 6 | [1, 1, 2, 6] |
| right | 3 | 1 | [1, 1, 2, 6] |
| right | 2 | 4 | [1, 1, 8, 6] |
| right | 1 | 12 | [1, 12, 8, 6] |
| right | 0 | 24 | [24, 12, 8, 6] |

## Complexity

- **Time:** O(n). Two passes.
- **Space:** O(1) extra. Only two checkpoint variables; the output array doesn't count, per the problem.

## Edge cases

| Case | Input | Result |
|---|---|---|
| One zero | `[1, 2, 0, 4]` | `[0, 0, 8, 0]` |
| Two zeros | `[0, 2, 0]` | `[0, 0, 0]` |
| Negatives | `[-1, 2, -3]` | `[-6, 3, -2]` |
| Two elements | `[3, 5]` | `[5, 3]` |

Zeros need no special case, which is a big advantage over the division idea.

## Transfer

- **560. Subarray Sum Equals K** and **303. Range Sum Query:** prefix **sums**, the same "everything before i" idea.
- **42. Trapping Rain Water:** max-from-left and max-from-right passes.

## Key learning

"Everything except i" splits into "left of i" and "right of i". Two passes, each carrying a running value, replace a nested loop.
