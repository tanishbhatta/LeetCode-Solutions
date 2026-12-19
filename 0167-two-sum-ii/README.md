# 167. Two Sum II: Input Array Is Sorted

**Pattern:** two pointers (opposite ends)
**Difficulty:** Medium · **Language:** C++

## Problem in one line

Given a **sorted** array and a target, return the **1-based** positions of the two numbers that add up to the target. Exactly one answer exists, and the same element can't be used twice.

## Brute force

Check every pair `(i, j)` with `j > i`.

- **Time:** O(n²). With n = 3 · 10⁴ that is about 4.5 · 10⁸ checks, which is too slow.
- **Why it's slow:** it never uses the fact that the array is sorted. It would do the same work on a shuffled array.

## Key observation

Look at the smallest and largest numbers together.

- If their sum is **too big**, the largest number is too big even with the smallest possible partner, so it can't be in the answer.
- If their sum is **too small**, the smallest number is too small even with the largest possible partner, so it can't be in the answer.

Either way, one number is ruled out per step.

## Approach

1. `left = 0`, `right = n - 1`.
2. While `left < right`:
   - `sum = items[left] + items[right]`
   - equal to target: return `left + 1`, `right + 1`
   - too big: `right--`
   - too small: `left++`

## Why it works (invariant)

> The answer pair always stays inside `[left, right]`.

A pointer only moves past a number that has been **proven** not to be in the answer (see the key observation). So the real pair is never skipped.

## Trace

`2 7 11 15`, target 9

| left | right | sum | action |
|---|---|---|---|
| 0 (2) | 3 (15) | 17 | too big, `right--` |
| 0 (2) | 2 (11) | 13 | too big, `right--` |
| 0 (2) | 1 (7) | 9 | **found**, print `1 2` |

## Complexity

- **Time:** O(n). Every step moves one pointer inward by 1, so the gap shrinks by 1 each time: at most n − 1 steps.
- **Space:** O(1) extra. The vector is passed by `const&`, so it isn't copied.

## Edge cases

| Case | Input | Output |
|---|---|---|
| n = 2, negative target | `-1 0`, target -1 | `1 2` |
| Equal values at different positions | `1 1`, target 2 | `1 2` |
| Same value can't be reused | `1 4 4`, target 8 | `2 3` |
| Answer is first and last | `2 3 4`, target 6 | `1 3` |
| Answer in the middle | `1 2 6 7 20 30`, target 13 | `3 4` |

## My mistakes

- **Brute force first:** `j` started at `1` instead of `i + 1`, so an element could pair with itself (`1 4 4`, target 8 gave `2 2`).
- **Retyping for LeetCode:** wrote `==` instead of `+` (the "sum" became 0 or 1), and `left--` instead of `left++`, which read `numbers[-1]` and crashed with an UndefinedBehaviorSanitizer error. Fix: copy the function, don't retype it.
- **Passing by value:** the first version copied the whole vector on every call. Changed to `const std::vector<int>&`.

## Transfer

- **1. Two Sum:** same question, **unsorted**, so use a hash map instead.
- **15. 3Sum:** sort, fix one number, run this two-pointer search on the rest.
- **11. Container With Most Water:** two pointers from the ends, move the one that can't improve the answer.

## Key learning

Sorted input often means two pointers. Each step must **rule out** one element for certain. That proof is what makes it safe to never look back.
