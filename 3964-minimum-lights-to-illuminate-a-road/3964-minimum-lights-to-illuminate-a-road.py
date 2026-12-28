import math 
class Solution:
    def minLights(self, lights: list[int]) -> int:
        n=len(lights)
        coverage=[False]*(n+1)
        count=0
        prevBoundary=0
        zeroCount=0
        diff=[0]*(n+1)
       
        for i in range(n):
            if(lights[i]!=0):
                mx=min(i+lights[i],n-1)
                mn=max(0,i-lights[i])
                diff[mn]+=1
                diff[mx+1]-=1
            else:
                zeroCount+=1
        
        if(zeroCount==n):
            return math.ceil(zeroCount/3)
        active=0
        for i in range(n):
            active+=diff[i]
            coverage[i]=active >0
        
        j=0
        while(j<n):
            if(coverage[j]==True):
                nonCoverage=j-prevBoundary
                count+=math.ceil(nonCoverage/3)
                while(j<n and coverage[j]==True):
                    j+=1
                prevBoundary=j
            else:
                j+=1
        
        count+=math.ceil((n-prevBoundary)/3)
            


        
       
        
        
        return count
        


        
        