# 49. Group Anagrams

**Pattern:** hash map with a canonical key
**Difficulty:** Medium · **Language:** Python

## Problem in one line

Group the strings so that every group holds words that are anagrams of each other.

## Brute force

Compare every pair of strings with the anagram check from 242: O(n² · k), where k is the word length.

## Key observation

All anagrams become the **same string when sorted**: `eat`, `tea` and `ate` all become `aet`. So the sorted word works as a **key**: words with the same key belong in the same group.

## Approach

1. Make an empty dictionary: sorted key → list of words.
2. For each word, sort its letters into a key.
3. Append the word to that key's list (creating the list the first time).
4. Return all the lists.

## Code

```python
class Solution(object):
    def groupAnagrams(self, strs):
        hash_fill = {}

        for st in strs:
            str_sort = "".join(sorted(st))

            if str_sort in hash_fill:
                hash_fill[str_sort].append(st)
            else:
                hash_fill[str_sort] = [st]

        return list(hash_fill.values())
```

`sorted(st)` returns a **list** of characters, and lists can't be dictionary keys. `"".join(...)` turns it back into a string, which can.

## Why it works

Two words are anagrams **exactly when** their sorted forms are equal. So "same key" and "same group" mean the same thing, and one dictionary lookup per word puts it in the right place.

## Trace

`["eat", "tea", "tan", "ate", "nat", "bat"]`

| word | key | dictionary after |
|---|---|---|
| eat | aet | {aet: [eat]} |
| tea | aet | {aet: [eat, tea]} |
| tan | ant | + {ant: [tan]} |
| ate | aet | aet: [eat, tea, ate] |
| nat | ant | ant: [tan, nat] |
| bat | abt | + {abt: [bat]} |

## Complexity

Let n = number of words, k = length of the longest word.

- **Time:** O(n · k log k). Sorting each word is O(k log k).
- **Space:** O(n · k). Every word and its key are stored.

## Faster key

Use the **letter counts** as the key instead of the sorted word: a tuple of 26 counts. Building it is O(k), so the total becomes O(n · k).

## Edge cases

| Case | Input | Result |
|---|---|---|
| Empty string | `[""]` | `[[""]]` |
| One word | `["a"]` | `[["a"]]` |
| No anagrams at all | `["ab", "cd"]` | `[["ab"], ["cd"]]` |

## Transfer

- **242. Valid Anagram:** the yes/no version for two strings.
- **249. Group Shifted Strings:** same idea with a different canonical key.

## Key learning

To group things that are "the same in some way", turn each one into a **canonical key** and use a dictionary. Choosing the key is the whole problem.
