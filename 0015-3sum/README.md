# 15. 3Sum

**Pattern:** sort + fix one + two pointers, with duplicate skipping
**Difficulty:** Medium · **Language:** C++

## Problem in one line

Return every **unique** triplet `a, b, c` in the array with `a + b + c = 0`. The same three values may not appear twice.

## Brute force

Try every triple of indexes: O(n³). With n = 3000 that's about 4.5 · 10⁹ checks. It also needs a set to remove repeated triplets.

## Key observation

Fix the first number `a`. Then `b + c = −a`, and that is **167. Two Sum II** on the sorted part of the array after `a`. So 3Sum is n runs of an O(n) two-pointer search.

## Approach

1. Sort the array.
2. For each index `i` (the fixed number):
   - If `nums[i]` equals `nums[i − 1]`, **skip** this round (`continue`).
   - `left = i + 1`, `right = n − 1`, `target = −nums[i]`.
   - Two pointers, as in 167:
     - sum too big: `right--`
     - sum too small: `left++`
     - sum equal: save the triplet, move **both** pointers, then skip repeats on each side.

## Why no duplicates

A repeated triplet could come from two places:

| Source | Example | Fix |
|---|---|---|
| The fixed number repeats | `-1 -1 0 1 2`: both −1s would be fixed | Look **back**: if `nums[i] == nums[i − 1]`, `continue`. The **first** copy runs, because it has the widest search range and finds everything the later copies would. |
| A pointer lands on a repeat after a find | `0 0 0 0 0` | After `left++`, **while** `nums[left] == nums[left − 1]` (and `left < right`), keep moving. Same for `right` with `right + 1`. |

**Why look back and not forward:** comparing with `i + 1` skips the **first** −1, and that loses `-1 -1 2`, which needs the second −1 as a partner.

**Why both pointers move after a find:** if one stayed, the other would need the same value to match again, which is the same triplet.

## Why it works (invariant)

Inside each round, the TP-1 invariant holds: every valid `(b, c)` pair for this `a` stays inside `[left, right]`, because each step only drops a number proven useless (too big with the smallest partner, or too small with the largest).

## Trace

Sorted: `-4 -1 -1 0 1 2`

| i | fixed | target | pairs found | note |
|---|---|---|---|---|
| 0 | −4 | 4 | none | |
| 1 | −1 | 1 | `-1 + 2`, `0 + 1` | → `-1 -1 2`, `-1 0 1` |
| 2 | −1 | | | same as previous: skipped |
| 3 | 0 | 0 | none | |

Output: `2` / `-1 -1 2` / `-1 0 1`

## Complexity

- **Time:** O(n²). The sort is O(n log n) and runs once. The search is n rounds of an O(n) two-pointer loop, which gives O(n²), the biggest term.
- **Space:** O(n) for the vector, not counting the output.

## Edge cases

| Case | Input | Output |
|---|---|---|
| No triplet | `0 1 1` | `0` |
| All zeros | `0 0 0` | `0 0 0` |
| Many zeros | `0 0 0 0 0` | `0 0 0` once |
| Repeats inside the pointer range | `-2 0 1 1 2 2` | `-2 0 2`, `-2 1 1` |
| All positive | `1 2 3 4` | `0` |
| Long run of repeats | `-2 1 1 1 1 1 1 1` | `-2 1 1` once (needs `while`, not `if`) |

## My mistakes

1. **Two pointers over the whole array plus a linear search for the third number.** It missed triplets and couldn't stop repeats. Fix: one `for` loop fixes `a`, and two pointers run only to its right.
2. **Moved pointers based on the fixed number** (`nums[i] > 0`) instead of comparing `sum` with `target`. Test `0 0 0` hung forever.
3. **No pointer movement after a find**, which made an infinite loop.
4. **Duplicate check looked forward** (`i + 1`), which lost `-1 -1 2`.
5. **Skip used `if` instead of `while`**, and `if / else if` instead of two separate loops, which missed long runs of repeats.
6. **LeetCode version** returned `vector<array<int, 3>>`. LeetCode's signature needs `vector<vector<int>>`.

## Transfer

- **167. Two Sum II:** the inner loop of this problem.
- **16. 3Sum Closest:** same structure, track the closest sum instead.
- **18. 4Sum:** fix two numbers, then two pointers.

## Key learning

Reduce kSum to (k − 1)Sum by fixing one number. On sorted input, repeats sit next to each other, so skip them by comparing with the **previous** value: once for the fixed number, and once per pointer after a find.
