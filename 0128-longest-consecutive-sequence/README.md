# 128. Longest Consecutive Sequence

**Pattern:** hash set (start only from sequence beginnings)
**Difficulty:** Medium · **Language:** Python

## Problem in one line

Given an **unsorted** array, return the length of the longest run of consecutive integers (like `1, 2, 3, 4`). Must be O(n).

## Brute force

Sort, then scan for runs. That's O(n log n), which breaks the O(n) requirement.

## Key observation

A run has exactly one **start**: a number `x` where `x - 1` is **not** in the array. If you only count forward from starts, every number gets counted once.

## Approach

1. Put every number in a hash map (`numray`), which gives O(1) membership checks and removes duplicates.
2. For each number `i`:
   - If `i - 1` is in the map, skip it. It's not a start.
   - Otherwise, count `i + 1`, `i + 2`, ... while they exist.
   - Keep the longest count.

## Why it works (invariant)

> The inner `while` loop only ever runs from the start of a run.

So each number is walked over by the inner loop **at most once in total**, across all starts. That's why there's a nested loop but the total work is still O(n).

Without the `i - 1` check, the input `[1, 2, 3, ..., n]` would count from every number: n + (n−1) + ... = O(n²).

## Code

```python
class Solution(object):
    def longestConsecutive(self, nums):
        numray = {}
        for index, ins in enumerate(nums):
            numray[ins] = index

        answ = 0
        for i in numray:
            count = 1
            if i-1 not in numray:
                while i+1 in numray:
                    count += 1
                    i += 1
                answ = max(count, answ)

        return answ
```

`numray` stores indexes, but they're never used. A `set(nums)` would do the same job.

## Trace

`[100, 4, 200, 1, 3, 2]`

| i | i − 1 present? | walk | count |
|---|---|---|---|
| 100 | no (99) | 101 missing | 1 |
| 4 | yes (3) | skip | |
| 200 | no | 201 missing | 1 |
| 1 | no (0) | 2, 3, 4 | **4** |
| 3 | yes | skip | |
| 2 | yes | skip | |

Answer: **4**.

## Complexity

- **Time:** O(n). Building the map is O(n), and the inner loop touches each number at most once overall.
- **Space:** O(n) for the map.

## Edge cases

| Case | Input | Result |
|---|---|---|
| Empty | `[]` | `0` |
| Duplicates | `[1, 2, 2, 3]` | `3` (map keys remove duplicates) |
| Negatives | `[-1, 0, 1]` | `3` |
| Two separate runs | `[1, 2, 100, 101, 102]` | `3` |

## Transfer

- **217. Contains Duplicate:** same "hash set membership in O(1)" tool.
- **Any "nested loop that's still O(n)" problem:** count how many times each element is touched in total, not loops times loops. Sliding window uses the same argument.

## Key learning

A nested loop isn't automatically O(n²). If each element is processed a bounded number of times **in total**, it's O(n). Starting only at `x` where `x − 1` is missing is what guarantees that here.
