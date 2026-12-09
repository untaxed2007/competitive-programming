#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = 4e18;

// Returns shortest distances from `src` to all nodes `0 .. n-1` (works for 1-indexed too if `n` is passed as `N + 1`)
vector<ll> dijkstra(int n, int src, const vector<vector<pair<int, ll>>>& adj) {
    vector<ll> dist(n, INF);
    // Min-heap storing {distance, node}
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        // Skip stale entries in the priority queue
        if (d > dist[u]) continue;

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    // 1-indexed graph (size n + 1)
    vector<vector<pair<int, ll>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        // adj[v].push_back({u, w}); // Uncomment for undirected graph
    }

    vector<ll> dist = dijkstra(n + 1, 1, adj);

    for (int i = 1; i <= n; i++) {
        if (dist[i] == INF) cout << -1 << " ";
        else cout << dist[i] << " ";
    }
    cout << "\n";

    return 0;
}
