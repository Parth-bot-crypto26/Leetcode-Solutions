class Solution {
public:
    int maxSum(vector<int>& nums, int k) {
        vector<int> bit_counts(32, 0);
        for(int x : nums){
            for(int i = 0; i < 30; ++i){
                if((x >> i) & 1){
                    bit_counts[i]++;
                }
            }
        }
        vector<long long> top_nums(k, 0);
        for(int i = 29; i >= 0; --i){
            int count = bit_counts[i];
            for(int j = 0; j < k && count > 0; ++j, --count){
                top_nums[j] |= (1LL << i);
            }
        }
        long long mod = 1e9 + 7;
        long long ans = 0;
        for(int i = 0; i < k; ++i){
            long long val = top_nums[i] % mod;
            ans = (ans + val * val) % mod;
        }
        return ans;
    }
};