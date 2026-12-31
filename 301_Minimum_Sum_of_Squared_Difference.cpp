class Solution {
public:
    long long minSumSquareDiff(vector<int>& nums1, vector<int>& nums2, int k1, int k2) {
        int n = nums1.size();
        long long k = (long long)k1 + k2;
        int max_val = 0;
        vector<long long> diffs(n);
        long long total_diff = 0;
        for (int i = 0; i < n; ++i) {
            diffs[i] = abs(nums1[i] - nums2[i]);
            total_diff += diffs[i];
            max_val = max(max_val, (int)diffs[i]);
        }  
        if (total_diff <= k) {
            return 0;
        } 
        vector<long long> count(max_val + 1, 0);
        for (int i = 0; i < n; ++i) {
            count[diffs[i]]++;
        }  
        for (int v = max_val; v > 0; --v) {
            if (count[v] == 0) continue;  
            long long take = min(k, count[v]);
            count[v] -= take;
            count[v - 1] += take;
            k -= take;           
            if (k == 0) break;
        }
        long long ans = 0;
        for (int v = 0; v <= max_val; ++v) {
            if (count[v] > 0) {
                ans += count[v] * (long long)v * v;
            }
        }
        return ans;
    }
};