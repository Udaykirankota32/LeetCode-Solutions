# Lab Notebook: LeetCode 3561, Resulting String After Adjacent Removals

| Field | Details |
| --- | --- |
| Date | 5 December 2026 |
| Language | C++ |
| Topic | Stack, simulation, adjacent-pair removal |
| Status | Solved with a stack in O(n) |

## 1. Problem

Given a string `s`, repeatedly remove the **leftmost** pair of adjacent characters that are consecutive in the alphabet (cyclic, so `a` and `z` count). Stop when no pair remains and return the result.

Pair test: `abs(x - y) == 1 || abs(x - y) == 25`

## 2. Hypothesis

Simulate the process directly: find a pair, remove it, repeat.

## 3. Experiment 1: batch sweep

```cpp
while(i<n1-1){
    if(abs(temp[i]-temp[i+1])==1 || abs(temp[i]-temp[i+1])==25){
        count++;
        i+=2;              // skip the pair, keep sweeping
    } else {
        s2+=temp[i]; i++;
    }
}
```

**Result:** 496 of 912 cases passed (Wrong Answer).

**Why it failed:**

- It removes many pairs per sweep, but the problem removes one leftmost pair at a time.
- After removing `(i, i+1)` it jumps to `i+2` and never checks the last kept character in `s2` against `temp[i+2]`. That pair is further left, so it should have been removed first.

**Counterexample `"bmnaz"`:**

| Process | Steps | Result |
| --- | --- | --- |
| Correct | remove `mn` → `baz`, remove `ba` → `z` | `z` |
| Experiment 1 | keep `b`, remove `mn`, then removes `az` in the same sweep | `b` (wrong) |

## 4. Experiment 2: single removal with re-scan

```cpp
if(abs(temp[i]-temp[i+1])==1 || abs(temp[i]-temp[i+1])==25){
    temp = s2 + temp.substr(i + 2);
    count++;
    break;
}
```

**Result:** Not recorded yet. Predicted Time Limit Exceeded.

| Aspect | Analysis |
| --- | --- |
| Correctness | Removes exactly the leftmost pair and restarts from the left |
| Cost per round | O(n) scan from index 0 plus O(n) string rebuild |
| Number of rounds | About n/2, for example `"abababab..."` |
| Total | O(n²), about 10¹⁰ operations at n = 10⁵ |

## 5. Final solution: stack

**Idea:** Keep a stack holding the pair-free prefix. For each character `c`, pop if the top and `c` are consecutive, otherwise push.

```cpp
class Solution {
public:
    string resultingString(string s) {
        string st;  // stack and final answer
        for (char c : s) {
            if (!st.empty()) {
                int d = abs(st.back() - c);
                if (d == 1 || d == 25) {
                    st.pop_back();
                    continue;
                }
            }
            st.push_back(c);
        }
        return st;
    }
};
```

**Trace on `"bmnaz"`:**

| Char | Action | Stack |
| --- | --- | --- |
| b | push | `b` |
| m | push | `bm` |
| n | pop (m,n) | `b` |
| a | pop (b,a) | empty |
| z | push | `z` |

Result: `z`

| Complexity | Value | Reason |
| --- | --- | --- |
| Time | O(n) | Each character is pushed once and popped at most once |
| Space | O(n) | The stack |

**Why it respects "leftmost":** The stack is always a pair-free prefix, so a new pair can only involve `back()` and the incoming character. Nothing to the left can change, so no re-scan is needed.

## 6. Dry run on a chained case: `"cdba"`

| Char | Action | Stack |
| --- | --- | --- |
| c | push | `c` |
| d | pop (c,d) | empty |
| b | push | `b` |
| a | pop (b,a) | empty |

Result: empty string. Chained removals are handled without any re-scan.

## 7. Mistakes made during the investigation

| # | Mistake | What happened | Lesson |
| --- | --- | --- | --- |
| 1 | Ignoring the "leftmost pair" requirement | Treated the problem as batch removal (`i += 2` inside a sweep) instead of one leftmost pair at a time | When a problem specifies an order of operations, it usually matters. Don't optimize it away without proof |
| 2 | Losing newly created pairs | In `"bmnaz"`, removing `mn` makes `b` and `a` adjacent, but the sweep had already moved past `b` | After a removal, check the new neighbours immediately |
| 3 | Rebuilding the string repeatedly | Removed one pair per round with `s2 + temp.substr(i + 2)` and restarted the scan: correct but O(n) per round | A correct simulation is not always an efficient one |
| 4 | Loop-control reset (checked, not a real bug here) | Suspected a stale `pairCount` could cause an infinite loop, but `count` is declared inside the loop, so it resets every pass | If a counter lives outside the loop, reset it every iteration. Verify a suspected bug against the actual code before recording it |
| 5 | Thinking locally instead of structurally | Kept improving the simulation instead of asking what must be remembered about the processed prefix. Only the last kept character matters, which is a stack | Look for an invariant that summarizes the processed portion of the input |

## 8. Conclusion and lessons

| Attempt | Model | Outcome | Lesson |
| --- | --- | --- | --- |
| 1 | Batch sweep | Wrong Answer (496/912) | Order of removals matters when they chain |
| 2 | Single removal, re-scan | Correct, O(n²) | Don't re-scan what is already known clean |
| 3 | Stack | Correct, O(n) | A pair-free prefix is a stack |

**Key takeaway:** The real problem is maintaining a pair-free prefix, not repeatedly modifying a string. The progression was wrong logic, then correct but slow, then correct and optimal.

**Pattern to remember:** If removing an element can create new matches with earlier elements, use a stack. The same pattern solves Remove All Adjacent Duplicates in String, Valid Parentheses, and Make The String Great.
