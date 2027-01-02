class Solution:
    def trap(self, height: list[int]) -> int:
        
        n = len(height)
        if n == 0:
            return 0

        ans = 0

        wall = height[0]
        wall_idx = 0
        count = 0
        sumV = 0

        for i in range(1, n):
            if height[i] >= wall:
                ans += count * wall - sumV    
                wall = height[i]             
                wall_idx = i
                count = sumV = 0
            else:
                count += 1
                sumV += height[i]

        wall = height[n - 1]
        count = sumV = 0

        for i in range(n - 2, wall_idx - 1, -1):
            if height[i] >= wall:
                ans += count * wall - sumV
                wall = height[i]
                count = sumV = 0
            else:
                count += 1
                sumV += height[i]

        return ans