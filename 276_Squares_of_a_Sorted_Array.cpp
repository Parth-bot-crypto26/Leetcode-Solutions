class Solution {
public:
    vector<int> sortedSquares(vector<int>& nums) {
        vector<int> result(nums.size());
        int left = 0, right = nums.size()-1, pos = nums.size()-1;
        while(left <= right){
            if(abs(nums[left]) > abs(nums[right])){
                result[pos] = nums[left]*nums[left];
                left++;
            }else{
                result[pos] = nums[right]*nums[right];
                right--;
            }
            pos--;
        }
        return result;
    }
};