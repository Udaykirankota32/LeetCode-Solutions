# LC 2295 — Replace Elements in an Array: Scientific Notes

Uday · DSA Prep · Solved 10 Dec 2026 · Language: C++

## 1. Problem Statement (Formal)

Given an array `nums` of length n with pairwise distinct values, and a sequence of m operations `ops[k] = (a_k, b_k)`, apply each operation in order: replace the value `a_k` in `nums` with `b_k`. Return the final array.

**Guarantees (the constraints that make the solution valid):**

- **G1 — Distinctness:** all values in `nums` are pairwise distinct at every moment.
- **G2 — Presence:** `a_k` exists in `nums` when operation k is applied.
- **G3 — Absence:** `b_k` does not exist in `nums` when operation k is applied.
- **Bounds:** 1 ≤ n, m ≤ 10⁵; 1 ≤ values ≤ 10⁶.

Note: G1 is preserved by every operation because of G3. Distinctness is therefore an invariant of the whole process, not just of the input.

## 2. The Bottleneck

An array answers the forward query *index → value* in O(1). Each operation instead asks the inverse query *value → index*.

| Approach | Cost per operation | Total | At n = m = 10⁵ |
|---|---|---|---|
| Linear scan | O(n) | O(n·m) | ~10¹⁰ steps → TLE |
| Inverse index | O(1) average | O(n + m) | ~2·10⁵ steps |

**Observation:** the bottleneck is not the replacement (O(1)) but the search. Eliminate the search.

## 3. Core Concept: The Inverse Index

**Definition.** Maintain a second structure `pos` such that for every value v currently in `nums`:

```
nums[pos[v]] = v
```

Because of G1, the mapping value → index is a bijection between the current values and the indices {0, …, n−1}. So `pos` is well defined: each value has exactly one position.

**Key structural fact.** An operation changes the value at an index, never the index itself. Therefore the update is:

1. `i ← pos[a]` — locate the old value.
2. `nums[i] ← b` — overwrite it in place.
3. `pos[b] ← i` — the new value inherits the same slot.
4. *(optional)* `erase pos[a]` — the old value has left the array.

## 4. Invariant and Proof of Correctness

**Invariant I.** Before and after every operation: for every value v present in `nums`, `pos[v]` is the index of v.

**Base case.** After initialisation (`pos[nums[i]] = i` for all i), I holds trivially.

**Inductive step.** Assume I holds before operation (a, b).

- By G2, a is present, so by I, `i = pos[a]` is its correct index.
- After `nums[i] = b`, the set of present values is (old set − {a}) ∪ {b}. Every other index is untouched, so their `pos` entries remain correct.
- `pos[b] = i` makes b's entry correct.
- Hence I holds after the operation. ∎

**Termination.** The loop runs exactly m times, each in O(1) average time.

## 5. Stale Keys: Why Skipping Erase Is Still Correct

If `pos[a]` is never erased, the map holds *stale keys*: entries for values no longer in `nums`. Invariant I says nothing about absent values, so stale keys do not break I.

**Claim.** A stale entry is never read.

**Proof.** The only read is `pos[a_k]`. By G2, `a_k` is present in `nums`, so by I its entry is correct. If `a_k` had earlier been removed and later re-inserted, the re-insertion `pos[b] = i` overwrote the stale entry. ∎

**Consequence.** Correctness without erase depends on guarantee G2. With erase, the stronger invariant holds: *the key set of `pos` equals the set of values in `nums`*. This is cleaner and bounds memory at n entries instead of up to n + m.

## 6. Experimental Verification (Dry Run)

Input: `nums = [1, 2, 4, 6]`, `ops = [[1,3], [4,7], [6,1]]`

| Step | Op | i | nums | pos (no erase) |
|---|---|---|---|---|
| init | — | — | [1, 2, 4, 6] | {1:0, 2:1, 4:2, 6:3} |
| 1 | (1→3) | 0 | [3, 2, 4, 6] | {1:0\*, 2:1, 4:2, 6:3, 3:0} |
| 2 | (4→7) | 2 | [3, 2, 7, 6] | {1:0\*, 2:1, 4:2\*, 6:3, 3:0, 7:2} |
| 3 | (6→1) | 3 | [3, 2, 7, 1] | {1:3, 2:1, 4:2\*, 6:3\*, 3:0, 7:2} |

`*` = stale key. Step 3 re-inserts value 1, overwriting its stale entry — exactly as the proof in Section 5 predicts.

Output: `[3, 2, 7, 1]` ✔

## 7. Implementations

### 7.1 Original Solution (accepted)

```cpp
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();
        unordered_map<int,int> mp;
        for (int i = 0; i < n; i++) mp[nums[i]] = i;
        for (auto each : operations) {
            if (mp.find(each[0]) != mp.end()) {
                auto it = mp.find(each[0]);
                nums[it->second] = each[1];
                mp[each[1]] = it->second;
            }
        }
        return nums;
    }
};
```

**Defects (performance, not correctness):**

| Issue | Effect | Fix |
|---|---|---|
| `auto each` | copies a `vector<int>` (heap allocation) every iteration | `const auto& op` |
| `find` called twice | two hash computations per operation | one lookup |
| `if` presence check | redundant under G2 | remove |
| no `erase` | map grows to n + m keys | erase old key |

### 7.2 Refined Hash-Map Version

```cpp
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int,int> pos;
        pos.reserve(nums.size() * 2);
        for (int i = 0; i < nums.size(); i++) pos[nums[i]] = i;

        for (const auto& op : operations) {
            int i = pos[op[0]];
            pos.erase(op[0]);
            nums[i] = op[1];
            pos[op[1]] = i;
        }
        return nums;
    }
};
```

### 7.3 Direct-Address Array Version (fastest)

Since values ≤ 10⁶, the universe of keys is small enough to index directly. This removes hashing entirely: no collisions, no rehashing, contiguous memory.

```cpp
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        vector<int> pos(1000001);
        for (int i = 0; i < nums.size(); i++) pos[nums[i]] = i;

        for (const auto& op : operations) {
            int i = pos[op[0]];
            nums[i] = op[1];
            pos[op[1]] = i;
        }
        return nums;
    }
};
```

## 8. Complexity Analysis

| Version | Time | Space |
|---|---|---|
| Linear scan | O(n·m) | O(1) |
| Hash map, no erase | O(n + m) average, O(n·m) worst | O(n + m) |
| Hash map, with erase | O(n + m) average, O(n·m) worst | O(n) |
| Direct-address array | O(n + m) worst case | O(V), V = 10⁶ |

**Hash map worst case:** `unordered_map` degrades if many keys collide (adversarial inputs). The direct-address array has no such case.

**Trade-off rule:** use a direct-address array when the value range V is ≤ ~10⁷ and known; use a hash map when values are large or sparse (e.g. up to 10⁹).

## 9. Generalised Principle

> **Pattern trigger:** distinct values + repeated *find-by-value* queries → maintain a value → index map alongside the array, and update both in the same step.

This is the general technique of keeping **two synchronised views** of the same data, each answering one direction of query in O(1). The cost is that every mutation must update both views — forgetting one breaks the invariant.

**Related problems using the same idea:**

- **LC 380** — Insert Delete GetRandom O(1): array + value→index map, with swap-to-end deletion.
- **LC 146** — LRU Cache: linked list + key→node map.
- **LC 1** — Two Sum: value→index map built on the fly.

## 10. Review Log

| Field | Entry |
|---|---|
| Problem | LC 2295 — Replace Elements in an Array |
| Date solved | 10 Dec 2026 |
| Solved cold? | Yes |
| Technique | Inverse index (value → position hash map) |
| Trigger line | Distinct values + find-by-value repeatedly → value→index map |
| Key lesson | Stale keys are safe only because the queried value is guaranteed present; erase for a clean invariant |
