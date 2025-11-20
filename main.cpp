#include <bits/stdc++.h>
using namespace std;

/*
 Regular Expression Matching using DP
 Supports:
   '.'  → matches any single character
   'x*' → matches zero or more of character x
 dp[i][j] = does s[i:] match p[j:]

 Time:  O(n * m)
 Space: O(n * m)
*/

bool isMatch(string s, string p) {
    int n = s.size();
    int m = p.size();

    vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));

    // Base case: empty string matches empty pattern
    dp[n][m] = true;

    // Fill the DP table from bottom-right to top-left
    for (int i = n; i >= 0; i--) {
        for (int j = m - 1; j >= 0; j--) {

            // Check if current characters match
            bool first_match = (i < n &&
                               (s[i] == p[j] || p[j] == '.'));

            // Case 1: Next char in pattern is '*'
            if (j + 1 < m && p[j + 1] == '*') {

                dp[i][j] =
                    // Case A: Ignore the "x*" pattern (match zero occurrences)
                    dp[i][j + 2] ||

                    // Case B: Use one "x*" occurrence if characters match
                    (first_match && dp[i + 1][j]);

            } else {
                // Case 2: Normal matching (no '*')
                dp[i][j] = first_match && dp[i + 1][j + 1];
            }
        }
    }

    return dp[0][0];
}

int main() {
    string s, p;

    cout << "Enter string: ";
    cin >> s;

    cout << "Enter pattern (with . and *): ";
    cin >> p;

    if (isMatch(s, p))
        cout << "MATCH\n";
    else
        cout << "NO MATCH\n";

    return 0;
}

