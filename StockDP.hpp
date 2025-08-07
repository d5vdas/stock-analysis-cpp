#ifndef STOCK_DP_HPP
#define STOCK_DP_HPP

#include <vector>
#include <algorithm>
inline double maxProfitK(const std::vector<double>& prices, int K) {
    int n = prices.size();
    if (K <= 0 || n < 2) return 0.0;
    // If unlimited trades effectively
    if (K >= n / 2) {
        double profit = 0;
        for (int i = 1; i < n; ++i)
            if (prices[i] > prices[i - 1])
                profit += prices[i] - prices[i - 1];
        return profit;
    }
    // dp[i][j]: max profit up to day j with at most i transactions
    std::vector<std::vector<double>> dp(K+1, std::vector<double>(n, 0.0));
    for (int i = 1; i <= K; ++i) {
        double bestPrev = -prices[0];
        for (int j = 1; j < n; ++j) {
            dp[i][j] = std::max(dp[i][j-1], prices[j] + bestPrev);
            bestPrev = std::max(bestPrev, dp[i-1][j] - prices[j]);
        }
    }
    return dp[K][n-1];
}

#endif // STOCK_DP_HPP
