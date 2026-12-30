class Solution:
    def numberOfSubarrays(self, nums: list[int], k: int) -> int:
        n=len(nums)
        count=0
        ans=0
        freq={}
        oddCount=[]
        freq[0]=1
        for each in nums:
            if(each%2!=0):
                count+=1
            freq[count]=freq.get(count,0)+1
            oddCount.append(count)
        i=0
        while(i<n):
            if(oddCount[i]>=k):
                remain=oddCount[i]-k
                ans+=freq[remain]
            i+=1
        return ans


        
        