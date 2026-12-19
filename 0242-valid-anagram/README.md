# 242. Valid Anagram

**Pattern:** hash map (frequency counting)
**Difficulty:** Easy · **Language:** Python

## Problem in one line

Return `True` if `t` uses exactly the same letters as `s`, the same number of times each.

## Brute force

Sort both strings and compare: O(n log n). Correct, but counting is faster.

## Key observation

Order doesn't matter, only **how many of each letter**. Two strings are anagrams exactly when their letter counts are equal.

## Approach

1. Count each character of `s` in `checks`.
2. Count each character of `t` in `checkt`.
3. Return whether the two dictionaries are equal.

## Code

```python
class Solution(object):
    def isAnagram(self, s, t):
        flag = False
        checks = {}
        checkt = {}

        for i in s:
            if i in checks:
                checks[i] += 1
            else:
                checks[i] = 0

        for j in t:
            if j in checkt:
                checkt[j] += 1
            else:
                checkt[j] = 0

        if checks == checkt:
            flag = True

        return flag
```

## A bug that cancels out

The first time a letter is seen, it's stored as **0**, not 1. So every count is one less than the real count.

It still works because **both** dictionaries are off by exactly one for every letter, so equal real counts give equal stored counts, and unequal ones stay unequal. A missing letter is still missing from the keys. It's correct by luck, though: if you ever compared one of these counts to a real number, it would be wrong. Starting at 1, or using `dict.get(c, 0) + 1`, avoids the trap.

## Trace

`s = "rat"`, `t = "tar"` → both become `{r: 0, a: 0, t: 0}` → equal → `True`.
`s = "aab"`, `t = "abb"` → `{a: 1, b: 0}` vs `{a: 0, b: 1}` → not equal → `False`.

## Complexity

- **Time:** O(n + m), one pass over each string.
- **Space:** O(1). Only lowercase English letters, so at most 26 keys per dictionary.

## Edge cases

| Case | s, t | Result |
|---|---|---|
| Different lengths | `"a"`, `"ab"` | `False` |
| Same letters, different counts | `"aab"`, `"abb"` | `False` |
| Identical | `"abc"`, `"abc"` | `True` |

A quick `len(s) != len(t)` check at the start can return `False` early.

## Transfer

- **49. Group Anagrams:** anagrams again, but grouping many strings with a shared key.
- **383. Ransom Note:** one count must "cover" another.
- **438. Find All Anagrams in a String:** the same counts inside a sliding window.

## Key learning

When order doesn't matter, compare **counts**, not sequences.
