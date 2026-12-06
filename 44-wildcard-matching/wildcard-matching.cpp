
class Solution {
public:
    vector<vector<int>> dp;

    bool f(int i, int j, string &s, string &p) {

        // Pattern exhausted
        if (j == p.size()) {
            return i == s.size();
        }

        // String exhausted
        if (i == s.size()) {
            for (int k = j; k < p.size(); k++) {
                if (p[k] != '*') return false;
            }
            return true;
        }

        // Memoization
        if (dp[i][j] != -1) {
            return dp[i][j];
        }

        bool match = (s[i] == p[j] || p[j] == '?');

        if (match) {
            return dp[i][j] = f(i + 1, j + 1, s, p);
        }

        if (p[j] == '*') {
            return dp[i][j] =
                f(i + 1, j, s, p) ||
                f(i, j + 1, s, p);
        }

        return dp[i][j] = false;
    }

    bool isMatch(string s, string p) {

        dp.assign(s.size() + 1,
                  vector<int>(p.size() + 1, -1));

        return f(0, 0, s, p);
    }
};
