class Solution {
public:
    long long minimumAverageDifference(vector<int>& nums) {
        long long  ans=0;
        long long n=nums.size();
        long long  minDiff=INT_MAX;
        long long sum=0;
        long long totalSum=accumulate(nums.begin(),nums.end(),0LL);

        for(long long i=0;i<n;i++){
            sum+=nums[i];
            long long  remainingSum=totalSum-sum;
            long long absDiff=0;
            if(i==n-1){
                absDiff=(totalSum/n);
            }
            else{
             absDiff = llabs((long long)(sum/(i+1)) -
                (long long)(remainingSum/(n-i-1)));
            }
            if(absDiff<minDiff){
                minDiff=absDiff;
                ans=i;
            }
        }
        return ans;
        
    }
};