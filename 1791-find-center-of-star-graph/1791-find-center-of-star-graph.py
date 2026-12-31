class Solution:
    def findCenter(self, edges: list[list[int]]) -> int:
        adj={}
        for u,v in edges:
            adj[u]=adj.get(u,0)+1
            adj[v]=adj.get(v,0)+1
        for key,value in adj.items():
            if(value!=1):
                ans=key
                break
            
        return ans
        