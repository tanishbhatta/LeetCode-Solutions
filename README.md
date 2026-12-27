# LeetCode Solutions

![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=flat&logo=c%2B%2B&logoColor=white)
![Python](https://img.shields.io/badge/Python-3776AB?style=flat&logo=python&logoColor=white)
![LeetCode](https://img.shields.io/badge/LeetCode-FFA116?style=flat&logo=leetcode&logoColor=black)

My LeetCode solutions in Python and C++. Every problem has a writeup that explains **why** the solution works, what it costs, and the mistakes I made on the way.

I'm a Grade 11 student learning DSA, moving from Python to C++.

## Problems

| # | Problem | Difficulty | Pattern | Lang | Folder |
|---:|---|---|---|---|---|
| 1 | [Two Sum](https://leetcode.com/problems/two-sum/) | Easy | Hash map | Python | [0001](./0001-two-sum/) |
| 11 | [Container With Most Water](https://leetcode.com/problems/container-with-most-water/) | Medium | Two pointers | C++ | [0011](./0011-container-with-most-water/) |
| 15 | [3Sum](https://leetcode.com/problems/3sum/) | Medium | Sort + two pointers | C++ | [0015](./0015-3sum/) |
| 20 | [Valid Parentheses](https://leetcode.com/problems/valid-parentheses/) | Easy | Stack | Python | [0020](./0020-valid-parentheses/) |
| 49 | [Group Anagrams](https://leetcode.com/problems/group-anagrams/) | Medium | Hash map (canonical key) | Python | [0049](./0049-group-anagrams/) |
| 121 | [Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) | Easy | One pass (min so far) | C++ | [0121](./0121-best-time-to-buy-and-sell-stock/) |
| 125 | [Valid Palindrome](https://leetcode.com/problems/valid-palindrome/) | Easy | Two pointers | C++ | [0125](./0125-valid-palindrome/) |
| 128 | [Longest Consecutive Sequence](https://leetcode.com/problems/longest-consecutive-sequence/) | Medium | Hash set | Python | [0128](./0128-longest-consecutive-sequence/) |
| 167 | [Two Sum II](https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/) | Medium | Two pointers | C++ | [0167](./0167-two-sum-ii/) |
| 209 | [Minimum Size Subarray Sum](https://leetcode.com/problems/minimum-size-subarray-sum/) | Medium | Sliding window (variable) | C++ | [0209](./0209-minimum-size-subarray-sum/) |
| 217 | [Contains Duplicate](https://leetcode.com/problems/contains-duplicate/) | Easy | Hash set | Python | [0217](./0217-contains-duplicate/) |
| 238 | [Product of Array Except Self](https://leetcode.com/problems/product-of-array-except-self/) | Medium | Prefix / suffix | Python | [0238](./0238-product-of-array-except-self/) |
| 242 | [Valid Anagram](https://leetcode.com/problems/valid-anagram/) | Easy | Frequency count | Python | [0242](./0242-valid-anagram/) |
| 347 | [Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/) | Medium | Hash map + sort | Python | [0347](./0347-top-k-frequent-elements/) |
| 560 | [Subarray Sum Equals K](https://leetcode.com/problems/subarray-sum-equals-k/) | Medium | Prefix sum + hash map | Python | [0560](./0560-subarray-sum-equals-k/) |
| 643 | [Maximum Average Subarray I](https://leetcode.com/problems/maximum-average-subarray-i/) | Easy | Sliding window (fixed) | C++ | [0643](./0643-maximum-average-subarray-i/) |
| 1752 | [Check if Array Is Sorted and Rotated](https://leetcode.com/problems/check-if-array-is-sorted-and-rotated/) | Easy | Circular scan | C++ | [1752](./1752-check-if-array-is-sorted-and-rotated/) |

## Progress

| Difficulty | Solved |
|---|---:|
| Easy | 8 |
| Medium | 9 |
| Hard | 0 |
| **Total** | **17** |

**Patterns so far:** hash map / set, stack, two pointers, prefix sums, sliding window
**Next:** sliding window with a hash map

## Structure

```
DSA/
├── README.md
├── 0001-two-sum/
│   ├── README.md        ← writeup
│   └── solution.py
├── 0167-two-sum-ii/
│   ├── README.md
│   └── solution.cpp
└── ...
```

Folders use the 4-digit problem number, so they sort in LeetCode order.

## What a writeup covers

1. **Problem in one line**
2. **Brute force**, and why it's too slow
3. **Key observation**: the idea that makes it faster
4. **Why it works**: the invariant
5. **Trace** of an example, step by step
6. **Complexity**, with the reason
7. **Edge cases**
8. **My mistakes**, where I have them
9. **Transfer**: related problems that use the same idea

---

Problems are from [LeetCode](https://leetcode.com). Solutions and writeups are my own.
