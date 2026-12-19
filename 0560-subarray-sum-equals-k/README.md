# 560. Subarray Sum Equals K

**Pattern:** prefix sum + hash map
**Difficulty:** Medium · **Language:** Python

## Problem in one line

Count how many **contiguous** subarrays add up to exactly `k`. Numbers can be negative.

## Brute force

For every start `i`, extend the end `j` and keep a running sum; count each time it equals `k`. O(n²) time, O(1) space. With n = 2 · 10⁴ that's about 2 · 10⁸ steps, which is too slow in Python.

## Why sliding window doesn't work

A sliding window assumes that growing the window makes the sum bigger. With **negative numbers** that's false, so you can't know whether to grow or shrink. A different tool is needed.

## Key observation

Let `prefix[j]` be the sum of the first j elements. The sum of a subarray is a **difference of two prefix sums**:

> sum(i..j) = prefix[j] − prefix[i − 1]

So "sum(i..j) = k" becomes "**prefix[i − 1] = prefix[j] − k**". For each `j`, the question is: **how many earlier prefix sums equal `prefix[j] − k`?** A hash map counting prefix sums answers that in O(1).

## Approach

1. `count = 0`, `running = 0`, and a map `seen = {0: 1}`. The `0: 1` stands for the empty prefix, so subarrays that start at index 0 are counted.
2. For each number:
   - add it to `running`
   - add `seen[running − k]` (0 if missing) to `count`
   - increase `seen[running]` by 1
3. Return `count`.

## Why it works (invariant)

> When processing index j, `seen` holds the count of every prefix sum ending **before** j.

Each earlier prefix equal to `running − k` marks exactly one start that makes a subarray ending at j sum to k. Look up **before** adding the current prefix, for the same reason Two Sum checks before storing.

## Trace

`nums = [1, 1, 1]`, `k = 2`

| num | running | running − k | found | count | seen after |
|---|---|---|---|---|---|
| | | | | 0 | {0: 1} |
| 1 | 1 | -1 | 0 | 0 | {0: 1, 1: 1} |
| 1 | 2 | 0 | 1 | 1 | {0: 1, 1: 1, 2: 1} |
| 1 | 3 | 1 | 1 | **2** | {..., 3: 1} |

## Complexity

- **Time:** O(n). One pass with O(1) average map operations.
- **Space:** O(n) for the map of prefix sums.

## Edge cases

| Case | Input | Result |
|---|---|---|
| Subarray starts at index 0 | `[3]`, k = 3 | `1` (needs the `{0: 1}` start) |
| Negatives | `[1, -1, 0]`, k = 0 | `3` |
| k = 0 with zeros | `[0, 0]`, k = 0 | `3` |
| No answer | `[1, 2]`, k = 5 | `0` |

## Code status

`solution.py` in this folder is an **unfinished attempt**, not the accepted submission. Its inner loop `for j in nums` takes the **values** of `nums`, then uses them as **indexes** in `nums[j]`. Paste your accepted code from LeetCode (Submissions tab) into `solution.py`.

## Transfer

- **1. Two Sum:** the same "have I seen what I need?" lookup, applied to prefix sums.
- **974. Subarray Sums Divisible by K:** count prefix sums by remainder.
- **525. Contiguous Array:** treat 0 as −1, then find prefix sums that repeat.

## Key learning

A subarray sum is a difference of two prefix sums. That turns "find a range" into "find an earlier value", which is a hash map question.
