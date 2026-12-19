# 1. Two Sum

**Pattern:** hash map lookup ("what do I need, have I seen it?")
**Difficulty:** Easy · **Language:** Python

## Problem in one line

Given an **unsorted** array and a target, return the indexes of the two different elements that add up to the target. Exactly one answer exists.

## Brute force

Check every pair `(i, j)` with `j > i`.

- **Time:** O(n²). With n = 10⁴ that is about 5 · 10⁷ pair checks.
- **Why it's slow:** for each number, it searches the whole rest of the array again to find its partner. The same search is repeated n times.

## Key observation

For a number `x`, its partner is **fixed**: it must be `target - x`. So the question is not "which pair works?" but "**have I already seen `target - x`?**"

A hash map answers "have I seen this value?" in O(1) on average, which replaces the inner loop.

## Approach

Keep a dictionary `seen` that maps **value → index** for every number already passed.

For each number at `index`:

1. Compute `need = target - number`.
2. If `need` is in `seen`, return `[seen[need], index]`.
3. Otherwise, store `number → index` in `seen`.

## Why it works (invariant)

> Before processing index `i`, `seen` holds **exactly** the numbers at indexes `0` to `i - 1`.

The answer pair is `(a, b)` with `a < b`. When the loop reaches `b`, the number at `a` is already in `seen`, so the lookup finds it. The pair can't be missed.

## The trap: check **before** you store

The order of steps 2 and 3 matters.

If you stored first, then for `nums = [3, 2, 4]`, `target = 6`, the number 3 would be stored, then look up `need = 3`, and find **itself**. That returns `[0, 0]`, which uses one element twice.

Checking first means `seen` never contains the current element, so a number can't pair with itself. Duplicates still work: in `[3, 3]`, the second 3 finds the first 3 at a different index.

## Code

Accepted LeetCode version. `solution.py` in this folder is an earlier local version with the same idea (`value_checker` instead of `seen`) and a small test at the bottom.

```python
class Solution(object):
    def twoSum(self, nums, target):
        seen = {}

        for index, number in enumerate(nums):
            need = target - number

            if need in seen:
                return [seen[need], index]

            seen[number] = index
```

## Trace

`nums = [2, 7, 11, 15]`, `target = 9`

| index | number | need | in seen? | action | seen after |
|---|---|---|---|---|---|
| 0 | 2 | 7 | no | store 2 → 0 | {2: 0} |
| 1 | 7 | 2 | **yes, at 0** | return [0, 1] | |

Trace with the trap: `nums = [3, 2, 4]`, `target = 6`

| index | number | need | in seen? | action | seen after |
|---|---|---|---|---|---|
| 0 | 3 | 3 | no (3 not stored yet) | store 3 → 0 | {3: 0} |
| 1 | 2 | 4 | no | store 2 → 1 | {3: 0, 2: 1} |
| 2 | 4 | 2 | **yes, at 1** | return [1, 2] | |

## Complexity

- **Time:** O(n). One pass, and each dictionary lookup and insert is O(1) on average.
- **Space:** O(n). In the worst case the answer is the last pair, so almost every number is stored first.

## Edge cases

| Case | Example | Result |
|---|---|---|
| Duplicates form the answer | `[3, 3]`, target 6 | `[0, 1]` |
| A number equal to half the target, alone | `[3, 2, 4]`, target 6 | `[1, 2]`, not `[0, 0]` |
| Negative numbers | `[-3, 4, 3, 90]`, target 0 | `[0, 2]` |
| Answer at the very end | `[1, 2, 3, 9]`, target 12 | `[2, 3]` |

## Transfer: 1 vs 167

| | 1. Two Sum | 167. Two Sum II |
|---|---|---|
| Input | unsorted | **sorted** |
| Method | hash map | two pointers |
| Time | O(n) | O(n) |
| Space | O(n) | **O(1)** |
| Indexes | 0-based | 1-based |

**Rule:** if the array is sorted, two pointers gets the same time with no extra memory. If it isn't sorted, sorting first costs O(n log n) **and** loses the original indexes, so use the hash map.

## Key learning

Brute force repeats the same search over and over. A hash map **remembers** what it has seen, so each search becomes one lookup. Check before storing, or an element can pair with itself.
