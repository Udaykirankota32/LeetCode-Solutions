# Maximum Subarray: Study Notes

**Date:** 8 December 2026 | **Language:** C++ | **Topic:** DP, Kadane's algorithm

---

## 1. Problem definition

Given an array `a[0..n-1]`, find the maximum sum over all **contiguous**, non-empty subarrays.

- Input: `[-2, 1, -3, 4, -1, 2, 1, -5, 4]`
- Output: `6`, from the subarray `[4, -1, 2, 1]`

---

## 2. Key concept: choosing the DP state

| Candidate state | Works? | Reason |
|---|---|---|
| `dp[i]` = best subarray within first `i` elements | No | You can't tell whether that subarray touches `i`, so you can't extend it. Contiguity is lost. |
| **`dp[i]` = best subarray sum that ends exactly at `i`** | **Yes** | Extending is always possible because the end is fixed. |

- **Vector length** is `n`, one state per index.
- **Final answer** is `max(dp[0..n-1])`, because the optimal subarray must end somewhere.

**Rule:** if a state fails, ask what information the next step needs. Here it needs to know where the subarray ends.

---

## 3. Recurrence and why it is correct

A subarray ending at `i` has exactly two forms:

1. **Length 1:** `[a[i]]`, which means starting fresh.
2. **Length >= 2:** `a[i]` plus a non-empty subarray ending at `i-1`, which means attaching.

```
dp[0] = a[0]
dp[i] = max( a[i],  a[i] + dp[i-1] )
ans   = max_i dp[i]
```

**Optimal substructure:** in Case 2, `a[i]` is added to every candidate left part. The total is largest when the left part is largest, and the largest left part ending at `i-1` is, by definition, `dp[i-1]`. So only one candidate needs checking.

**Decision rule:** if `dp[i-1] > 0`, attach. If `dp[i-1] <= 0`, start fresh. A negative prefix never helps.

### Worked example of the two cases

`a = [3, -5, 4]`, `i = 2` (so `a[i] = 4`). All subarrays ending at index 2:

| Subarray | Case | Sum |
|---|---|---|
| `[4]` | 1: `a[i]` alone | 4 |
| `[-5, 4]` | 2: attached to `[-5]` | -1 |
| `[3, -5, 4]` | 2: attached to `[3, -5]` | 2 |

`dp[1] = max(-5, 3 + -5) = -2`, so `dp[2] = max(4, 4 + -2) = 4`. Best is `[4]`: start fresh.

---

## 4. Evolution of the solution

| Stage | Idea | Time | Space |
|---|---|---|---|
| 1. Brute force | All pairs (i, j), inner loop to sum | O(n^3) | O(1) |
| 2. Running sum | Sum(i, j+1) = Sum(i, j) + a[j+1] | O(n^2) | O(1) |
| 3. Recursion | `f(i) = max(a[i], a[i] + f(i-1))` | O(n^2) overall | O(n) stack |
| 4. Memoization | Cache each `f(i)` | O(n) | O(n) |
| 5. Tabulation | Fill `dp` left to right | O(n) | O(n) |
| 6. Kadane | Keep only `dp[i-1]` in one variable | O(n) | O(1) |

**Trigger for each step:**

- 1 to 2: repeated summation of overlapping ranges.
- 2 to 3: for a fixed end, the sums are related, so find the choice at the end index.
- 3 to 4: the same `f(i)` is recomputed many times.
- 4 to 5: flip the direction, since `f(i)` depends only on smaller indices.
- 5 to 6: `dp[i]` uses only `dp[i-1]`, so the array is unnecessary.

---

## 5. C++ implementations

### Brute force with running sum, O(n^2)

```cpp
int maxSubArray(vector<int>& a) {
    int n = a.size(), ans = INT_MIN;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += a[j];
            ans = max(ans, sum);
        }
    }
    return ans;
}
```

### Memoization, O(n)

```cpp
int f(int i, vector<int>& a, vector<int>& memo) {
    if (i == 0) return a[0];
    if (memo[i] != INT_MIN) return memo[i];
    return memo[i] = max(a[i], a[i] + f(i - 1, a, memo));
}
int maxSubArray(vector<int>& a) {
    int n = a.size();
    vector<int> memo(n, INT_MIN);
    int ans = INT_MIN;
    for (int i = 0; i < n; i++) ans = max(ans, f(i, a, memo));
    return ans;
}
```

### Tabulation, O(n) time and space

```cpp
int maxSubArray(vector<int>& a) {
    int n = a.size();
    vector<int> dp(n);
    dp[0] = a[0];
    int ans = dp[0];
    for (int i = 1; i < n; i++) {
        dp[i] = max(a[i], a[i] + dp[i - 1]);
        ans = max(ans, dp[i]);
    }
    return ans;
}
```

### Kadane, O(n) time and O(1) space

```cpp
int maxSubArray(vector<int>& a) {
    int cur = a[0], ans = a[0];
    for (int i = 1; i < (int)a.size(); i++) {
        cur = max(a[i], cur + a[i]);
        ans = max(ans, cur);
    }
    return ans;
}
```

---

## 6. Dry run

`a = [-2, 1, -3, 4, -1, 2, 1, -5, 4]`

| i | a[i] | dp[i] | Decision |
|---|------|-------|----------|
| 0 | -2 | -2 | base |
| 1 | 1 | 1 | fresh (prev -2 < 0) |
| 2 | -3 | -2 | attach (1 + -3) |
| 3 | 4 | 4 | fresh (prev -2 < 0) |
| 4 | -1 | 3 | attach |
| 5 | 2 | 5 | attach |
| 6 | 1 | **6** | attach, the maximum |
| 7 | -5 | 1 | attach |
| 8 | 4 | 5 | attach |

**Answer = 6**

---

## 7. Common pitfalls

- **Initialising `ans = 0`** is wrong for all-negative arrays. For `[-3, -1, -2]` the answer is `-1`, not `0`. Use `a[0]` or `INT_MIN`.
- **Initialising `cur = 0` and resetting to 0** gives the same bug, because the subarray must be non-empty.
- **Overflow:** for large inputs use `long long`.
- **Not tracking the answer separately:** `dp[n-1]` is not the answer, since the best subarray can end anywhere.

---

## 8. Transferable pattern

1. Brute force first.
2. Spot repeated work.
3. Fix an anchor, such as an end index.
4. List the choices at that anchor.
5. Write the recurrence, then memoize.
6. Convert to tabulation, then check which earlier states are really used to shrink the space.

**Same family of problems:** Maximum Product Subarray (LC 152), Best Time to Buy and Sell Stock (LC 121), House Robber (LC 198), Longest Increasing Subsequence (LC 300).

---

## 9. Practice

- For `a = [2, -1, 3]`, compute `dp[0]`, `dp[1]`, `dp[2]` by hand and label each step "fresh" or "attach".
- Then try Maximum Product Subarray (LC 152) using the same process.
