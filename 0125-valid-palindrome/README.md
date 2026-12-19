# 125. Valid Palindrome

**Pattern:** two pointers (opposite ends, with skipping)
**Difficulty:** Easy · **Language:** C++

## Problem in one line

Return whether a string reads the same forwards and backwards after **ignoring non-alphanumeric characters** and **ignoring case**.

## Brute force

Build a cleaned, lowercase copy of the string, reverse it, and compare. O(n) time but O(n) extra space for the copies.

## Key observation

A palindrome check only ever compares character `i` from the left with character `i` from the right. Two pointers can do that directly on the original string, skipping characters that don't count, with no copy.

## Approach

1. `left = 0`, `right = length - 1`.
2. While `left < right`:
   - move `left` forward past non-alphanumeric characters
   - move `right` backward past non-alphanumeric characters
   - if `tolower(s[left]) != tolower(s[right])`, return `false`
   - move both inward
3. Return `true`.

## Why it works (invariant)

> Every pair of valid characters outside `[left, right]` has already been matched.

When the pointers meet or cross, every pair has been checked, so the string is a palindrome.

**Detail:** the inner skip loops also check `left < right`. Without that, a string of only symbols like `".,"` would run a pointer off the end.

## Code

```cpp
#include <cctype>
class Solution {
public:
    bool isPalindrome(string s) {
        int left = 0;
        int right = s.length() - 1;
        while (left < right){
            while (left < right && !isalnum(s[left])) left++;
            while (left < right && !isalnum(s[right])) right--;
            if (tolower(s[left]) != tolower(s[right])) return false;
            left++;
            right--;
        };
        return true;
    };
};
```

## Trace

`s = "A b,a"`

| left | right | chars | action |
|---|---|---|---|
| 0 | 4 | `A`, `a` | same after `tolower`, move both |
| 1 → 2 | 3 → 2 | skip the space and the comma, both land on `b` | same, move both, loop ends |

Result: `true`.

## Complexity

- **Time:** O(n). Each pointer only moves inward, so each character is visited at most once.
- **Space:** O(n) as written, because `string s` is passed **by value** (a copy). The algorithm itself uses O(1); `const string& s` would make the whole thing O(1).

## Edge cases

| Case | Input | Result |
|---|---|---|
| Classic | `"A man, a plan, a canal: Panama"` | `true` |
| Mismatch | `"race a car"` | `false` |
| Only symbols / spaces | `" "` | `true` (empty after cleaning) |
| Digits count | `"0P"` | `false` |

## Transfer

- **680. Valid Palindrome II:** same pointers, but allowed to delete one character.
- **167. Two Sum II:** same "two pointers from the ends" shape.

## Key learning

Two pointers from both ends can skip characters in place, so no cleaned copy is needed. Always guard inner skip loops with the same bound as the outer loop.
