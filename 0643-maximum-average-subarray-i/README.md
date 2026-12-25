# 643. Maximum Average Subarray I

**Pattern:** sliding window (fixed size)
**Difficulty:** Easy · **Language:** C++

## Problem in one line

Return the biggest average of any `k` numbers in a row.

## Brute force

Add up every window from scratch: O(n · k). With n = 10⁵ and k = 5 · 10⁴ that is about 2.5 · 10⁹ additions, which is too slow.

## Key observation

Two windows next to each other share all but two numbers. So the new sum is the old sum, plus the number that **enters**, minus the number that **leaves**. Each number is added at most once and subtracted at most once, so `k` doesn't affect the cost.

## Trace

`1 12 -5 -6 50 3`, k = 4

| Window | Leaves | Enters | Sum | Average |
|---|---:|---:|---:|---:|
| `1 12 -5 -6` | | | 2 | 0.5 |
| `12 -5 -6 50` | 1 | 50 | 51 | **12.75** |
| `-5 -6 50 3` | 12 | 3 | 42 | 10.5 |

## Complexity

- **Time:** O(n)
- **Space:** O(1) extra

## Edge cases

| Case | Input | Output |
|---|---|---|
| All negative | `-5 -2 -3 -1 -4`, k = 2 | -2 |
| Window is the whole array | `1 2 3 5`, k = 4 | 2.75 |
| Window of one | `3 9 2 7 4`, k = 1 | 9 |

## My mistakes

- Started the best average at 0, which fails when every average is negative.
- Compared each window with the previous one instead of the best so far. `3 9 2 7 4` with k = 1 gave 7 instead of 9.
- Used `float` for the running sum. It keeps only about 7 digits, so the sum can drift on large inputs. `double` fixes it.

## Transfer

- **209. Minimum Size Subarray Sum:** also a sliding window, but its size changes.
