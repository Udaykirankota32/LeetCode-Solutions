#include<bits/stdc++.h>
class Solution {
public:
    bool canMeasureWater(int x, int y, int target) {
        int gd=gcd(x,y);
        if(target>x+y) return false;
        if(target%gd==0) return true;
        return false;
        
    }
};