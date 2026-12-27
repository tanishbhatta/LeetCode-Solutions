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
