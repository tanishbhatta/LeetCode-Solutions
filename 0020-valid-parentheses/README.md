# 20. Valid Parentheses

**Pattern:** stack (LIFO matching)
**Difficulty:** Easy · **Language:** Python

## Problem in one line

Given a string of `()[]{}`, return whether every bracket is closed by the **same type** in the **correct order**.

## Key observation

A closing bracket must match the **most recently opened bracket that is still open**. "Most recent first" is **Last-In, First-Out**, which is exactly what a stack gives you.

Counting brackets is not enough: `([)]` has one of each pair but is invalid, because `)` arrives while `[` is the most recent open bracket.

## Approach

Keep a stack of opening brackets that are still unmatched. Use a dictionary that maps each **closing** bracket to its **opening** partner.

For each character `c`:

1. **Opening bracket:** push it.
2. **Closing bracket:**
   - If the stack is empty, there is nothing to close: return `False`.
   - If the top is not the matching opener: return `False`.
   - Otherwise, pop.

After the loop, return `True` only if the stack is **empty**.

## Why it works (invariant)

> After processing each character, the stack holds **exactly** the brackets that are opened but not yet closed, in the order they were opened. The top is the one that must close next.

So when a closing bracket arrives, the top is the **only** bracket it is allowed to close. If it doesn't match, no later character can fix the order, so returning `False` immediately is safe.

## The two traps

Both are checks that are easy to forget, and each one fails a different input:

| Forgotten check | Failing input | What goes wrong |
|---|---|---|
| Stack empty before reading the top | `")"` | reading the top of an empty stack crashes (in C++ it's undefined behavior) |
| Stack empty at the end | `"(("` | every character "passes", but nothing was closed, so it must be `False` |

The code handles the first with `if stk and ...` and the second with the final `not stk`.

## Code

Accepted LeetCode version. `solution.py` in this folder is an **earlier attempt** that pairs the first bracket with the last one, which fails on inputs like `"()[]"`. See "My mistakes" below.

```python
class Solution(object):
    def isValid(self, s):
        """
        :type s: str
        :rtype: bool
        """
        stk = []
        hashmap = {
            ')': '(',
            '}': '{',
            ']': '['
        }

        for c in s:
            if c in hashmap:
                if stk and stk[-1] == hashmap[c]:
                    stk.pop()
                else:
                    return False
            else:
                stk.append(c)

        return True if not stk else False
```

**Why the dictionary maps closing to opening:** `c in hashmap` tells you in one step whether `c` is a closer, and `hashmap[c]` gives the opener the top must equal.

## Trace

Valid: `s = "{[]}"`

| c | type | stack before | action | stack after |
|---|---|---|---|---|
| `{` | open | [] | push | [`{`] |
| `[` | open | [`{`] | push | [`{`, `[`] |
| `]` | close | [`{`, `[`] | top `[` matches, pop | [`{`] |
| `}` | close | [`{`] | top `{` matches, pop | [] |

End: stack empty, so `True`.

Invalid: `s = "([)]"`

| c | type | stack before | action | stack after |
|---|---|---|---|---|
| `(` | open | [] | push | [`(`] |
| `[` | open | [`(`] | push | [`(`, `[`] |
| `)` | close | [`(`, `[`] | top is `[`, needs `(`: **return False** | |

## Complexity

- **Time:** O(n). Each character is pushed at most once and popped at most once, and each dictionary lookup is O(1).
- **Space:** O(n). In the worst case, such as `"(((("`, every character is pushed.

## Edge cases

| Case | Input | Result |
|---|---|---|
| Single closer | `")"` | `False` (empty-stack check) |
| Only openers | `"(("` | `False` (final empty check) |
| Wrong order | `"([)]"` | `False` |
| Nested | `"{[]}"` | `True` |
| Side by side | `"()[]{}"` | `True` |
| Odd length | `"(()"` | `False` (an odd length can never be valid, a possible early exit) |

## My mistakes

- **First attempt (`solution.py`):** matched brackets from the two ends of the string (first with last). That only works for fully nested input like `"({[]})"`. `"()[]"` is valid but its first and last characters are `(` and `]`. The fix was realizing a closer must match the **most recent** opener, not the outermost one, which is what a stack tracks.

## Transfer

The same "match with the most recent open item" idea appears in:

- **155. Min Stack**: a stack that also tracks the current minimum
- **150. Evaluate Reverse Polish Notation**: push numbers, pop two when an operator arrives
- **739. Daily Temperatures**: a monotonic stack, where the top is the most recent unresolved day

## Key learning

When something must be matched with **the most recent unfinished thing**, use a stack. Check for an empty stack **before** reading the top, and check for an empty stack **at the end**.
