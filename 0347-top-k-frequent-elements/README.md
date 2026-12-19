# 347. Top K Frequent Elements

**Pattern:** hash map counting + sort by frequency
**Difficulty:** Medium · **Language:** Python

## Problem in one line

Return the `k` values that appear most often in `nums`, in any order.

## Brute force

For each distinct value, count it with a full scan: O(n · m), where m is the number of distinct values.

## Key observation

Count everything **once** with a dictionary. After that, the problem is "pick the k biggest counts", which is a sorting (or heap) problem on m items, not n.

## Approach

1. Build `frequency`: value → count.
2. Sort the distinct values by their count, highest first.
3. Return the first `k`.

## Code

```python
class Solution(object):
    def topKFrequent(self, nums, k):
        frequency = {}
        for n in nums:
            frequency[n] = frequency.get(n, 0) + 1
        sorted_dict = sorted(frequency.keys(), key=frequency.get, reverse=True)

        return sorted_dict[:k]
```

- `frequency.get(n, 0) + 1` counts without an `if` for the first time a value appears.
- `key=frequency.get` sorts the **values** by their **counts**, not by the values themselves.

## Trace

`nums = [1, 1, 1, 2, 2, 3]`, `k = 2`

- `frequency = {1: 3, 2: 2, 3: 1}`
- sorted by count, highest first: `[1, 2, 3]`
- first 2: `[1, 2]`

## Complexity

Let n = length of `nums`, m = number of distinct values.

- **Time:** O(n + m log m). Counting is O(n); sorting the m distinct values is O(m log m).
- **Space:** O(m) for the dictionary and the sorted list.

## Faster options

The problem's follow-up asks for better than O(n log n).

| Method | Time | Idea |
|---|---|---|
| Sort (this solution) | O(n + m log m) | sort all distinct values |
| Min-heap of size k | O(n + m log k) | keep only the k best seen so far |
| Bucket sort | O(n) | `bucket[c]` = values that appear exactly c times; a count can't exceed n, so walk buckets from n down |

## Edge cases

| Case | Input | Result |
|---|---|---|
| k equals the number of distinct values | `[1, 2]`, k = 2 | `[1, 2]` |
| Single element | `[1]`, k = 1 | `[1]` |
| Negatives | `[-1, -1, 2]`, k = 1 | `[-1]` |

## Transfer

- **692. Top K Frequent Words:** same, plus a tie-break rule.
- **215. Kth Largest Element:** the heap-of-size-k idea.
- **451. Sort Characters by Frequency:** count, then order by count.

## Key learning

Count once with a dictionary, then solve the smaller problem on the counts. "Top k" questions usually have a heap or bucket version that beats a full sort.
