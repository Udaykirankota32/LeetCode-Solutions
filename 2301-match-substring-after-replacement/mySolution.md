# LeetCode 2301: Match Substring After Replacement

*Study notes: problem, reasoning, code, and the concepts behind it*

## 1. Problem statement

Given strings `s` and `sub`, and a list `mappings` where each entry `[old, new]` means a character `old` in `sub` may be replaced by `new`.

Rules:

1. Each **character position** of `sub` can be replaced **at most once**.
2. **No chaining**: after `e -> 3`, you cannot apply `3 -> 7` to the same position.
3. Return `true` if `sub` can be made a substring of `s`.

Example: `s = "fool3e7bar"`, `sub = "leet"`, mappings `e->3`, `t->7`, `t->8`. Answer: `true`, because `leet` becomes `l3e7`.

## 2. Why the first approach failed

The first idea was: *mutate `sub` using the mappings, then test `newS in s`.*

| Flaw | Explanation |
|---|---|
| Permanent mutation | Replacing `e` with `3` destroys the original `e`, so `l3e7` can never be built. |
| Replaces every occurrence | Each position should be decided independently, not all at once. |
| Chaining | A later mapping `3 -> 7` would be applied to an already-replaced character, which is illegal. |
| Original never tested | The un-replaced `sub` is only checked after a change happens. |
| Order dependence | The answer changes with the order of `mappings`, but it should not. |

Generating every possible string is also a poor idea: with several choices per position the count grows **exponentially**.

## 3. Key insight: flip the question

- Old question: *What strings can `sub` become?*
- New question: *Placed on a window of `s`, is `sub` compatible with it at every position?*

Each position of `sub` is **independent**. Position `j` only has to be compatible with the single character `s[i+j]` it lines up with.

**Compatibility rule** for `a = sub[j]` and `b = s[i+j]`:

- `a == b` (no replacement needed), **or**
- the pair `(a, b)` exists in `mappings` (one replacement fixes it).

The direction matters: `[old, new]` means the character in `sub` becomes the character in `s`.

This rule enforces all three problem rules automatically: one comparison per position (at most one replacement), only direct pairs looked up (no chaining), and every `j` judged on its own (independence).

## 4. Sliding window vocabulary (the part that caused confusion)

| Term | Value | Meaning |
|---|---|---|
| Window length | `k = len(sub)` | `sub` must fit exactly on top of `s`. |
| Number of start positions | `n - k + 1` | How many places the window can sit before it hangs off the end. |
| Last valid start | `n - k` | A later start would run past the end of `s`. |

Think of `sub` as a **ruler of length `k`** slid along `s`. The ruler never changes size. Only its starting point `i` moves.

Example: `n = 10`, `k = 4`. Starts are `i = 0..6`, so `range(n - k + 1) = range(7)`. The last window covers indices 6 to 9.

If `k > n`, the range is empty and the answer is `False`, which is correct.

## 5. Algorithm

1. Store every mapping pair in a hash set for O(1) lookup.
2. For each window start `i` from `0` to `n - k`:
   1. For each position `j` from `0` to `k - 1`, compare `a = sub[j]` with `b = s[i + j]`.
   2. If `a != b` **and** `(a, b)` is not in the set, this window **fails**: stop checking it.
   3. If all `k` positions pass, return `True`.
3. If no window succeeds, return `False`.

**Important:** one failed position kills the **whole window**. We do not skip that character and continue. All `k` positions must pass.

## 6. Python solution

```python
class Solution:
    def matchReplacement(self, s: str, sub: str, mappings: list[list[str]]) -> bool:
        ok = set()
        for old, new in mappings:
            ok.add((old, new))          # allowed: sub char -> s char

        n, k = len(s), len(sub)

        for i in range(n - k + 1):      # each window start in s
            for j in range(k):
                a = sub[j]              # char in sub
                b = s[i + j]            # char in s
                if a != b and (a, b) not in ok:
                    break               # this window fails
            else:
                return True             # no break: every position matched
        return False
```

## 7. C++ solution

```cpp
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool ok[128][128] = {};                 // ok[old][new]
        for (auto& m : mappings)
            ok[(int)m[0]][(int)m[1]] = true;

        int n = s.size(), k = sub.size();

        for (int i = 0; i + k <= n; i++) {
            bool match = true;
            for (int j = 0; j < k; j++) {
                char a = sub[j], b = s[i + j];
                if (a != b && !ok[(int)a][(int)b]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }
        return false;
    }
};
```

Characters are letters and digits, so every ASCII code is below 128 and the 128x128 table is safe.

## 8. Line-by-line reasoning

| Line | Why it is written this way |
|---|---|
| `ok = set()` of tuples | The inner loop asks "is `(a, b)` allowed?" millions of times. A set answers in O(1); a list would scan every mapping. |
| Tuple `(old, new)` | Order encodes direction. Tuples are hashable, lists are not. |
| `range(n - k + 1)` | Exactly the valid window starts. |
| `a = sub[j]`, `b = s[i + j]` | Index, do not slice: no new strings are created, and we can stop at the first bad position. |
| `a != b and (a, b) not in ok` | Negation of the compatibility rule. Checking `a != b` first short-circuits, so the set lookup is skipped for equal characters. |
| `break` | One bad position makes the window useless. |
| `else` / `return True` | Runs only if the inner loop was never interrupted by `break`. |
| Final `return False` | Reached only if every window failed. |

## 9. The `for ... else` construct

> An `else` attached to a loop runs **only if the loop finishes without hitting `break`**.

- Indentation decides ownership. `else` aligned with `for j` belongs to the **inner loop**. `else` aligned with `if` would be a normal if-else.
- It is valid Python, not a syntax error.

| Inner loop outcome | `else` runs? | Meaning here |
|---|---|---|
| `break` at some `j` | No | A position failed, window is bad |
| All `j` done, no `break` | Yes | All `k` positions passed, window matches |

Equivalent flag version (same behaviour):

```python
for i in range(n - k + 1):
    match = True
    for j in range(k):
        if sub[j] != s[i + j] and (sub[j], s[i + j]) not in ok:
            match = False
            break
    if match:
        return True
return False
```

## 10. Worked traces

**Trace A** (`s = "abxd"`, `sub = "bc"`, mapping `c -> x`; `n = 4`, `k = 2`, starts `0, 1, 2`)

| i | Window | j = 0 | j = 1 | Result |
|---|---|---|---|---|
| 0 | `ab` | `b` vs `a`: not equal, not in `ok` -> **break** | not checked | window fails |
| 1 | `bx` | `b` = `b` passes | `c` vs `x`: `(c,x)` in `ok` passes | no break, `else` runs, **True** |

**Trace B** (`s = "fool3e7bar"`, `sub = "leet"`, window `i = 3` is `l3e7`)

| j | a | b | Reason |
|---|---|---|---|
| 0 | l | l | equal |
| 1 | e | 3 | `(e,3)` in `ok` |
| 2 | e | e | equal |
| 3 | t | 7 | `(t,7)` in `ok` |

The same `e` became `3` at one position and stayed `e` at another. The mutation approach could never do this.

## 11. Complexity

- **Time:** `O((n - k + 1) * k)`, at most about 6.25 million steps for `n = 5000`. Lookups are O(1).
- **Space:** `O(m)` for the Python set of `m` mappings; `O(1)` for the fixed 128x128 C++ table.

## 12. Edge cases

- Empty `mappings` and `sub` already inside `s`: returns `True` (equal characters need no mapping).
- `k > n`: no windows, returns `False`.
- Mapping direction reversed (`s` char to `sub` char): wrong answer. Always `sub` char -> `s` char.

## 13. Concepts to carry forward

1. **Do not mutate input when choices are independent.** Compare instead of transform.
2. **Preprocess relations into a lookup structure** (hash set or small boolean table).
3. **Sliding window with early `break`.** The worst case is bounded, the average case is much faster.
4. **Window length vs number of positions.** Length is `k`; positions are `n - k + 1`.
5. **A single failure invalidates the whole placement** when all positions must pass.
6. **Direction matters** in mappings.

## 14. Practice

- Trace by hand: `s = "abc"`, `sub = "ab"`, `mappings = [["b","c"]]`. Which `i` makes the `else` run, and at which `j` does the other window break?
- Rewrite the lookup as a dict of sets: `ok[old] = {new1, new2}` and check `b in ok.get(a, ())`.
- Related pattern problems: wildcard matching, rotate-and-match variants, character-compatibility substring checks.
