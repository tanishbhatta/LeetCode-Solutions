# 11. Container With Most Water

**Pattern:** two pointers (opposite ends)
**Difficulty:** Medium · **Language:** C++

## Problem in one line

Pick two vertical lines that hold the most water between them. Water = width × shorter line.

## Brute force

Check every pair: O(n²). With n = 10⁵ that is about 5 · 10⁹ pairs, which is too slow.

## Key observation

Start with the widest pair. The shorter line has already had its best result, because every other pair that uses it is narrower and its water level can't go above that line. So it's safe to drop it.

If both lines are equal, both can be dropped for the same reason.

## Trace

`1 8 6 2 5 4 8 3 7`

| left | right | width | water | best | move |
|---|---|---|---|---|---|
| 0 (1) | 8 (7) | 8 | 8 | 8 | `left++` |
| 1 (8) | 8 (7) | 7 | 49 | **49** | `right--` |
| 1 (8) | 7 (3) | 6 | 18 | 49 | `right--` |
| 1 (8) | 6 (8) | 5 | 40 | 49 | both |
| 2 (6) | 5 (4) | 3 | 12 | 49 | `right--` |
| 2 (6) | 4 (5) | 2 | 10 | 49 | `right--` |
| 2 (6) | 3 (2) | 1 | 2 | 49 | `right--` |

## Complexity

- **Time:** O(n)
- **Space:** O(1) extra

## My mistakes

- Multiplied height × height at first. The second number is the **distance** between the lines.
- Stored every water amount in a vector, then searched for the biggest. Keeping only the best so far is enough.

## Transfer

- **167. Two Sum II:** same pointers, and each move also rules out one element for good.
