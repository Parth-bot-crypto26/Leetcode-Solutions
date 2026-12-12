class Solution {
public:
    int reverseDegree(string s) {
        int sum = 0;
        for(int i = 0; i < s.length(); i++){
            int stringIdx = i+1;
            int reverseIdx = 26 - (s[i] - 'a');
            sum += stringIdx * reverseIdx;
        }
        return sum;
    }
};