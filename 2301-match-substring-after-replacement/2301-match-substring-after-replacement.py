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