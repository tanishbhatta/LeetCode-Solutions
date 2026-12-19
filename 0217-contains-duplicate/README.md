# 217. Contains Duplicate

**Pattern:** hash set
**Difficulty:** Easy · **Language:** Python

## Problem in one line

Return `True` if any value appears at least twice in the array.

## Brute force

Compare every pair: O(n²). Or sort and compare neighbors: O(n log n). (The old attempt in `Unsigned Folder/Valid-Duplicate.py` was the sort idea.)

## Key observation

A **set** keeps only one copy of each value. If the set is smaller than the array, something was thrown away, so there was a duplicate.

## Code

```python
class Solution(object):
    def containsDuplicate(self, nums):
        return len(nums) != len(set(nums))
```

## Why it works

`set(nums)` has one entry per **distinct** value. `len(nums) == len(set(nums))` exactly when every value is distinct. Any difference means at least one value repeated.

## Trace

`[1, 2, 3, 1]` → `set = {1, 2, 3}` → lengths 4 vs 3 → `True`.

## Complexity

- **Time:** O(n). Building the set inserts each element once, O(1) on average.
- **Space:** O(n) for the set.

## Alternative: stop early

The one-liner always builds the **whole** set, even if the duplicate is at index 1. Checking while inserting can return as soon as it finds one:

```python
class Solution(object):
    def containsDuplicate(self, nums):
        checking = {}

        for number in nums:
            if number in checking:
                return True

            checking[number] = True

        return False
```

Same worst case, but faster when the duplicate appears early. (Your earlier notes used this version.)

## Edge cases

| Case | Input | Result |
|---|---|---|
| Single element | `[1]` | `False` |
| Duplicate at the start | `[5, 5, 1, 2]` | `True` |
| All the same | `[7, 7, 7]` | `True` |
| Negatives | `[-1, 1]` | `False` |

## Transfer

- **1. Two Sum** and **128. Longest Consecutive Sequence:** same "have I seen this?" set/map lookup.
- **219. Contains Duplicate II:** a duplicate within distance k, so a set plus a sliding window.

## Key learning

"Have I seen this value before?" is a hash set question. A set's size counts distinct values for free.
