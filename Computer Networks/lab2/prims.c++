#include <iostream>
#include <vector>
#include <queue>
#include <utility>

using namespace std;

typedef pair<int, int> pii; // {weight, target_node}
// PQ Item: {weight, {u, v}} to track edges clearly
typedef pair<int, pair<int, int>> PqEdge;

char getNodeName(int i) { return 'a' + i; }

void primsMST(int V, vector<vector<pii>>& adj) {
    priority_queue<PqEdge, vector<PqEdge>, greater<PqEdge>> pq;
    int mst_cost = 0;
    vector<bool> visited(V, false);
    vector<pair<int, int>> mst_edges;

    // Start at node 'a' (0)
    int start_node = 0;
    visited[start_node] = true;

    // Add initial edges
    for (auto& edge : adj[start_node]) {
        pq.push({edge.first, {start_node, edge.second}});
    }

    while (!pq.empty()) {
        PqEdge top = pq.top();
        pq.pop();

        int w = top.first;
        int u = top.second.first;
        int v = top.second.second;

        if (visited[u] && visited[v]) continue;

        mst_edges.push_back({u, v});
        mst_cost += w;

        int newNode = visited[u] ? v : u;
        visited[newNode] = true;

        for (auto& edge : adj[newNode]) {
            int weight = edge.first;
            int neighbor = edge.second;
            if (!visited[neighbor]) {
                pq.push({weight, {newNode, neighbor}});
            }
        }
    }

    cout << "--- Prim's Algorithm Output ---" << endl;
    cout << "Total Cost: " << mst_cost << endl;
    cout << "Selected Edges:" << endl;
    for (auto& e : mst_edges) {
        cout << getNodeName(e.first) << " - " << getNodeName(e.second) << endl;
    }
}

int main() {
    int V = 9;
    vector<vector<pii>> adj(V);

    auto addEdge = [&](int u, int v, int w) {
        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    };

    // Adding edges from the image
    addEdge(0, 1, 4);  // a-b
    addEdge(0, 7, 8);  // a-h
    addEdge(1, 2, 8);  // b-c
    addEdge(1, 7, 11); // b-h
    addEdge(7, 8, 7);  // h-i
    addEdge(7, 6, 1);  // h-g
    addEdge(8, 2, 2);  // i-c
    addEdge(8, 6, 6);  // i-g
    addEdge(2, 3, 7);  // c-d
    addEdge(2, 5, 4);  // c-f
    addEdge(6, 5, 2);  // g-f
    addEdge(3, 4, 9);  // d-e
    addEdge(3, 5, 14); // d-f
    addEdge(5, 4, 10); // f-e

    primsMST(V, adj);
    return 0;
}