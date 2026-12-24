# 121. Best Time to Buy and Sell Stock

**Pattern:** one pass, keep the minimum so far
**Difficulty:** Easy · **Language:** C++

## Problem in one line

Buy on one day and sell on a later day, once. Return the biggest profit, or 0 if there isn't one.

## Brute force

Check every pair of days: O(n²). With n = 10⁵ that is about 5 · 10⁹ pairs, which is too slow.

## Key observation

Pretend I must sell today. The best I could have done is buy at the **lowest price so far**. A higher old price can never give more, so one number is enough to remember.

## Trace

`7 1 5 3 6 4`

| Today's price | 7 | 1 | 5 | 3 | 6 | 4 |
|---|---|---|---|---|---|---|
| Lowest so far | 7 | 1 | 1 | 1 | 1 | 1 |
| Profit if sold today | 0 | 0 | 4 | 2 | **5** | 3 |

## Complexity

- **Time:** O(n)
- **Space:** O(1) extra

## Edge cases

| Case | Input | Output |
|---|---|---|
| Prices only fall | `7 6 4 3 1` | 0 |
| One day | `5` | 0 |
| Lowest price comes too late | `5 9 1 3` | 4 |

## My mistakes

- Started with two pointers from both ends, like problem 11. It can't work here: `5 9 1 3` and `5 1 2 3` have the same ends but need opposite moves.

## Transfer

- **11. Container With Most Water:** also keeps only the best answer so far.
