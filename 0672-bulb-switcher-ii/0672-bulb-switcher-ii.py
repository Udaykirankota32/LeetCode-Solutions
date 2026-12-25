class Solution:
    def flipLights(self, n: int, presses: int) -> int:
        n = min(n, 3)
        states = set()

        for mask in range(16):
            c = bin(mask).count('1')
            if c > presses or (presses - c) % 2 != 0:
                continue

            bulbs = [1] * n                      # all on at start
            for i in range(n):
                if mask & 1:                     # button 1: all
                    bulbs[i] ^= 1
                if mask & 2 and i % 2 == 1:      # button 2: even bulbs
                    bulbs[i] ^= 1
                if mask & 4 and i % 2 == 0:      # button 3: odd bulbs
                    bulbs[i] ^= 1
                if mask & 8 and i % 3 == 0:      # button 4: 1, 4, 7...
                    bulbs[i] ^= 1

            states.add(tuple(bulbs))             # lists can't go in a set

        return len(states)