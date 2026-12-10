class Solution {
public:
    int poorPigs(int buckets, int minutesToDie, int minutesToTest) {
        int states = minutesToTest / minutesToDie + 1;   // outcomes per pig
        int pigs = 0;
        long long cover = 1;                             
        while (cover < buckets) {
            cover *= states;
            pigs++;
        }
        return pigs;
    }
};