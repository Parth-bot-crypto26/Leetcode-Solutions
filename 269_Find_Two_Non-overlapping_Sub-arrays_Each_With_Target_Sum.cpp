class Solution {
public:
    int minSumOfLengths(vector<int>& arr, int target) {
        int n = arr.size();
        vector<int> min_len(n, INT_MAX / 2);
        
        int left = 0, sum = 0;
        int min_so_far = INT_MAX / 2;
        int ans = INT_MAX;
        
        for (int right = 0; right < n; ++right) {
            sum += arr[right];
            
            while (sum > target) {
                sum -= arr[left];
                left++;
            }
            
            if (sum == target) {
                int curr_len = right - left + 1;
                if (left > 0 && min_len[left - 1] != INT_MAX / 2) {
                    ans = min(ans, curr_len + min_len[left - 1]);
                }
                min_so_far = min(min_so_far, curr_len);
            }
            
            min_len[right] = min_so_far;
        }
        
        return ans >= INT_MAX / 2 ? -1 : ans;
    }
};