#include "matcher.h"
#include <iostream>
#include <algorithm>

using namespace std;

vector<vector<int>> calculateDPTable(string s1, string s2) {
    int n = s1.length();
    int m = s2.length();
    // Create a 2D table filled with 0s
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    // Initialize the first row and column
    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;

    // Fill the table using the Edit Distance formula
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1]; // Match! No cost.
            } else {
                // Pick the minimum of: Deletion, Insertion, or Substitution
                dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
            }
        }
    }
    return dp;
}

void printAlignment(string s1, string s2, const vector<vector<int>>& dp) {
    string res1 = "", res2 = "", matchLine = "";
    int i = s1.length(), j = s2.length();

    while (i > 0 || j > 0) {
        // Diagonal Move: Match or Substitution
        if (i > 0 && j > 0 && (dp[i][j] == dp[i-1][j-1] || dp[i][j] == dp[i-1][j-1] + 1)) {
            res1 += s1[i-1];
            res2 += s2[j-1];
            matchLine += (s1[i-1] == s2[j-1]) ? "|" : ".";
            i--; j--;
        } 
        // Up Move: Deletion
        else if (i > 0) {
            res1 += s1[i-1];
            res2 += "-";
            matchLine += " ";
            i--;
        } 
        // Left Move: Insertion
        else {
            res1 += "-";
            res2 += s2[j-1];
            matchLine += " ";
            j--;
        }
    }
    // Reverse because we backtracked
    reverse(res1.begin(), res1.end());
    reverse(res2.begin(), res2.end());
    reverse(matchLine.begin(), matchLine.end());

    cout << "\n--- Alignment Result ---\n";
    cout << res1 << "\n" << matchLine << "\n" << res2 << endl;
}