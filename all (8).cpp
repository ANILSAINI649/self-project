#include <bits/stdc++.h>
using namespace std;

pair<bool, vector<int>> topological_sort_kahn(int V, const vector<vector<int>>& adj) {
    vector<int> indeg(V, 0);
    for (int u = 0; u < V; ++u)
        for (int v : adj[u]) indeg[v]++;
    queue<int> q;
    for (int i = 0; i < V; ++i) if (indeg[i] == 0) q.push(i);
    vector<int> order; order.reserve(V);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    if ((int)order.size() != V) return {true, {}};
    return {false, order};
}

pair<vector<long long>, bool> bellman_ford(int N, int src, const vector<tuple<int,int,long long>>& edges) {
    const long long INF = LLONG_MAX / 4;
    vector<long long> dist(N, INF);
    dist[src] = 0;
    for (int i = 0; i < N-1; ++i) {
        bool any = false;
        for (auto &e : edges) {
            int u,v; long long w; tie(u,v,w) = e;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                any = true;
            }
        }
        if (!any) break;
    }
    bool neg_cycle = false;
    for (auto &e : edges) {
        int u,v; long long w; tie(u,v,w) = e;
        if (dist[u] != INF && dist[u] + w < dist[v]) neg_cycle = true;
    }
    return {dist, neg_cycle};
}

vector<vector<long long>> floyd_warshall(int N, const vector<vector<long long>>& adjmat) {
    const long long INF = LLONG_MAX / 4;
    vector<vector<long long>> d = adjmat;
    for (int k = 0; k < N; ++k)
        for (int i = 0; i < N; ++i)
            if (d[i][k] != INF)
                for (int j = 0; j < N; ++j)
                    if (d[k][j] != INF && d[i][k] + d[k][j] < d[i][j])
                        d[i][j] = d[i][k] + d[k][j];
    return d;
}

void print_vector_ll(const vector<long long>& v) {
    const long long INF = LLONG_MAX / 4;
    for (auto x : v) cout << (x >= INF/2 ? "INF" : to_string(x)) << " ";
    cout << "\n";
}

void print_matrix(const vector<vector<long long>>& m) {
    const long long INF = LLONG_MAX / 4;
    for (auto &row : m) {
        for (auto x : row) cout << (x >= INF/2 ? "INF" : to_string(x)) << " ";
        cout << "\n";
    }
}

int main() {
    vector<vector<int>> tasks_adj(6);
    tasks_adj[0].push_back(2);
    tasks_adj[1].push_back(2);
    tasks_adj[2].push_back(3);
    tasks_adj[3].push_back(4);
    tasks_adj[5].push_back(4);

    auto topo_res = topological_sort_kahn(6, tasks_adj);
    if (topo_res.first) cout << "Cycle detected in tasks\n";
    else { for (int x : topo_res.second) cout << x << " "; cout << "\n"; }

    vector<tuple<int,int,long long>> edges = {
        {0,1,6},{0,2,7},{1,2,8},{1,3,5},{1,4,-4},
        {2,3,-3},{2,4,9},{3,1,-2},{4,3,7}
    };
    auto bf_res = bellman_ford(5, 0, edges);
    if (bf_res.second) cout << "Negative cycle detected\n";
    print_vector_ll(bf_res.first);

    const long long INF = LLONG_MAX / 4;
    vector<vector<long long>> adjmat(5, vector<long long>(5, INF));
    for (int i = 0; i < 5; ++i) adjmat[i][i] = 0;
    for (auto &e : edges) {
        int u,v; long long w; tie(u,v,w) = e;
        adjmat[u][v] = min(adjmat[u][v], w);
    }
    auto fw = floyd_warshall(5, adjmat);
    print_matrix(fw);
}