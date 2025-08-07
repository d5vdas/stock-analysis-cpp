#include <bits/stdc++.h>
#include "SegmentTree.hpp"
#include "CompanyGraph.hpp"
#include "StockDP.hpp"
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Load prices.csv
    vector<double> prices;
    {
        ifstream in("prices.csv");
        string line;
        while (getline(in, line)) {
            string date, ps;
            stringstream ss(line);
            getline(ss, date, ',');
            getline(ss, ps, ',');
            prices.push_back(stod(ps));
        }
    }
    int N = prices.size();

    // Build segment trees
    SegmentTree<double, plus<>> segSum(prices, {}, 0.0);
    SegmentTree<double, function<double(double,double)>> segMax(
        prices, [](double a,double b){ return max(a,b); }, -1e300
    );
    SegmentTree<double, function<double(double,double)>> segMin(
        prices, [](double a,double b){ return min(a,b); }, 1e300
    );
    vector<double> sqR(N-1);
    for (int i = 1; i < N; ++i) {
        double d = prices[i] - prices[i-1];
        sqR[i-1] = d*d;
    }
    SegmentTree<double, plus<>> segVol(sqR, {}, 0.0);

    vector<int> up(N-1), down(N-1);
    for (int i = 1; i < N; ++i) {
        up[i-1]   = prices[i] > prices[i-1];
        down[i-1] = prices[i] < prices[i-1];
    }
    SegmentTree<int, plus<>> segUp(up, {}, 0);
    SegmentTree<int, plus<>> segDown(down, {}, 0);

    // Load company graph
    int M = 100;
    CompanyGraph graph(M);
    {
        ifstream fin("relationships.csv");
        int u, v;
        while (fin >> u >> v) {
            graph.addEdge(u, v);
        }
    }

    // Update helper
    auto updatePrice = [&](int idx, double v){
        prices[idx] = v;
        segSum.update(idx, v);
        segMax.update(idx, v);
        segMin.update(idx, v);
        if (idx > 0) {
            double d = prices[idx] - prices[idx-1];
            segVol.update(idx-1, d*d);
            segUp.update(idx-1, d>0);
            segDown.update(idx-1, d<0);
        }
        if (idx+1 < N) {
            double d = prices[idx+1] - prices[idx];
            segVol.update(idx, d*d);
            segUp.update(idx, d>0);
            segDown.update(idx, d<0);
        }
    };

    // Interactive CLI
    cout << "Welcome to Stock Analysis CLI!" << endl;
    cout << "Available commands:" << endl;
    cout << "  MAX L R    - Maximum price between L and R" << endl;
    cout << "  MIN L R    - Minimum price between L and R" << endl;
    cout << "  AVG L R    - Average price between L and R" << endl;
    cout << "  VOL L R    - Volatility between L and R" << endl;
    cout << "  CUMRET L R - Cumulative return from L to R" << endl;
    cout << "  UP L R     - Count of up-days L to R" << endl;
    cout << "  DOWN L R   - Count of down-days L to R" << endl;
    cout << "  PROFIT K   - Max profit with up to K transactions" << endl;
    cout << "  PATH u v   - Shortest path u->v in company graph" << endl;
    cout << "  NEIGH u    - List neighbors of company u" << endl;
    cout << "  UPDATE i v - Update price at index i to v" << endl;
    cout << "  EXIT       - Quit the program" << endl;

    while (true) {
        cout << endl << ">> ";
        string cmd;
        cin >> cmd;
        if (!cin) break;
        if (cmd == "EXIT") {
            cout << "Exiting. Goodbye!" << endl;
            break;
        } else if (cmd == "UPDATE") {
            int idx; double v;
            cin >> idx >> v;
            updatePrice(idx, v);
            cout << "Price at " << idx << " updated to " << v << endl;
        } else if (cmd == "MAX") {
            int L, R; cin >> L >> R;
            cout << "Max price [" << L << "," << R << "] = "
                 << segMax.query(L, R) << endl;
        } else if (cmd == "MIN") {
            int L, R; cin >> L >> R;
            cout << "Min price [" << L << "," << R << "] = "
                 << segMin.query(L, R) << endl;
        } else if (cmd == "AVG") {
            int L, R; cin >> L >> R;
            cout << "Avg price [" << L << "," << R << "] = "
                 << segSum.query(L, R) / (R - L + 1) << endl;
        } else if (cmd == "VOL") {
            int L, R; cin >> L >> R;
            if (L >= R) cout << "Volatility = 0" << endl;
            else {
                double s = segVol.query(L, R - 1);
                cout << "Volatility [" << L << "," << R << "] = "
                     << sqrt(s / (R - L)) << endl;
            }
        } else if (cmd == "CUMRET") {
            int L, R; cin >> L >> R;
            cout << "Cumulative return [" << L << "," << R << "] = "
                 << (prices[R] / prices[L] - 1) << endl;
        } else if (cmd == "UP") {
            int L, R; cin >> L >> R;
            cout << "Up-days [" << L << "," << R << "] = "
                 << segUp.query(L, R - 1) << endl;
        } else if (cmd == "DOWN") {
            int L, R; cin >> L >> R;
            cout << "Down-days [" << L << "," << R << "] = "
                 << segDown.query(L, R - 1) << endl;
        } else if (cmd == "PROFIT") {
            int K; cin >> K;
            cout << "Max profit with up to " << K << " transactions = "
                 << maxProfitK(prices, K) << endl;
        } else if (cmd == "PATH") {
            int u, v; cin >> u >> v;
            int d = graph.shortestPath(u, v);
            if (d >= 0)
                cout << "Shortest path from " << u << " to " << v << " = " << d << endl;
            else
                cout << "No path from " << u << " to " << v << endl;
        } else if (cmd == "NEIGH") {
            int u; cin >> u;
            cout << "Neighbors of " << u << ": ";
            for (int v : graph.neighbors(u)) cout << v << " ";
            cout << endl;
        } else {
            cout << "Invalid command. Type EXIT to quit." << endl;
        }
    }
    return 0;
}
