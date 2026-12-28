class Solution {
public:
    vector<string> removeInvalidParentheses(string s) {
        int left = 0, right = 0;
        for (char c : s) {
            if (c == '(') {
                left++;
            } else if (c == ')') {
                if (left > 0) left--;
                else right++;
            }
        }
        unordered_set<string> seen;
        string path;
        dfs(s, 0, left, right, 0, path, seen);
        return vector<string>(seen.begin(), seen.end());
    }

private:
    void dfs(const string& s, int idx, int left, int right, int open, string& path, unordered_set<string>& seen) {
        if (idx == (int)s.size()) {
            if (left == 0 && right == 0 && open == 0) {
                seen.insert(path);
            }
            return;
        }
        char c = s[idx];
        if (c == '(') {
            if (left > 0) {
                dfs(s, idx + 1, left - 1, right, open, path, seen);
            }
            path.push_back(c);
            dfs(s, idx + 1, left, right, open + 1, path, seen);
            path.pop_back();
        } else if (c == ')') {
            if (right > 0) {
                dfs(s, idx + 1, left, right - 1, open, path, seen);
            }
            if (open > 0) {
                path.push_back(c);
                dfs(s, idx + 1, left, right, open - 1, path, seen);
                path.pop_back();
            }
        } else {
            path.push_back(c);
            dfs(s, idx + 1, left, right, open, path, seen);
            path.pop_back();
        }
    }
};