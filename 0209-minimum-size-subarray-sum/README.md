# 209. Minimum Size Subarray Sum

**Pattern:** sliding window (variable size)
**Difficulty:** Medium · **Language:** C++

## Problem in one line

Return the length of the shortest run of numbers whose sum is at least `target`, or 0 if there isn't one.

## Brute force

Try every start and add numbers until the sum is big enough: O(n²). With n = 10⁵ that is up to about 5 · 10⁹ additions, which is too slow.

## Key observation

All numbers are positive, so adding one always makes the sum bigger and dropping one always makes it smaller. When the start moves, the old sum can be kept: only one number leaves. So each number enters on the right, and while the sum is big enough, save the length and drop from the left.

## Trace

`2 3 1 2 4 3`, target = 7

| Enters | Sum | Lengths saved | Window after dropping | Best |
|---:|---:|---|---|---:|
| 2 | 2 | | `2` | |
| 3 | 5 | | `2 3` | |
| 1 | 6 | | `2 3 1` | |
| 2 | 8 | 4 | `3 1 2` | 4 |
| 4 | 10 | 4, 3 | `2 4` | 3 |
| 3 | 9 | 3, 2 | `3` | **2** |

## Complexity

- **Time:** O(n). The `while` is inside a `for`, but `left` only moves forward, so each number enters once and leaves at most once.
- **Space:** O(1) extra

## Edge cases

| Case | Input | Output |
|---|---|---|
| No window is big enough | `1 1 1 1 1 1 1 1`, target 11 | 0 |
| The whole array is the answer | `1 2 3 4 5`, target 15 | 5 |
| One number needs many drops | `1 1 1 1 10`, target 10 | 1 |
| Sum goes past the target | `1 2 3 99 50 1`, target 100 | 2 |

## My mistakes

- Checked for a sum equal to the target. The problem says at least.
- Stopped the loop when the last number entered, so the last window was never shrunk.
- Saved the length after dropping, when the window was no longer big enough.
- Kept patching index bugs. It worked once I rebuilt it in four small steps: enter, leave, save the best, handle no answer.

## Transfer

- **643. Maximum Average Subarray I:** the same idea with a fixed window size.
- **3. Longest Substring Without Repeating Characters:** the window also grows and shrinks, but the rule is about repeats instead of a sum.
