#include <iostream>
#include <vector>
#include <queue>
#include <climits> // For INT_MAX

using namespace std;

// Pair: {node, weight} or {distance, node}
typedef pair<int, int> pii; 

// Helper to convert index 0 back to 'a', 1 to 'b', etc.
char getNodeName(int i) {
    return 'a' + i;
}

void dijkstra(int V, vector<vector<pii>>& adj, int src) {
    // Priority Queue stores {distance, node}
    // 'greater' ensures the smallest distance is popped first (Min-Heap)
    priority_queue<pii, vector<pii>, greater<pii>> pq;

    // Vector for distances, initialized to Infinity
    vector<int> dist(V, INT_MAX);

    // Step 1: Initialize Source
    dist[src] = 0;
    pq.push({0, src});

    // Step 2: Process the Queue
    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        // Optimization: If current d is greater than the already found shortest
        // distance to u, skip it.
        if (d > dist[u]) continue;

        // Step 3: Iterate through neighbors of u
        for (auto& edge : adj[u]) {
            int v = edge.first;      // Neighbor node
            int weight = edge.second; // Edge weight

            // Relaxation Step:
            // If path through u is shorter than current known path to v
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }

    // Output the results
    cout << "Shortest path lengths from source '" << getNodeName(src) << "':" << endl;
    cout << "-----------------------------------" << endl;
    cout << "Dest\tLength" << endl;
    for (int i = 0; i < V; i++) {
        cout << getNodeName(i) << "\t" << dist[i] << endl;
    }
}

int main() {
    int V = 9; // 9 Nodes: a through i
    vector<vector<pii>> adj(V);

    // Helper lambda to add undirected edges
    // Stored as {neighbor, weight}
    auto addEdge = [&](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };

    // Constructing the graph from your image:
    // Mapping: a=0, b=1, c=2, d=3, e=4, f=5, g=6, h=7, i=8
    
    addEdge(0, 1, 4);  // a - b (4)
    addEdge(0, 7, 8);  // a - h (8)
    
    addEdge(1, 2, 8);  // b - c (8)
    addEdge(1, 7, 11); // b - h (11)
    
    addEdge(2, 3, 7);  // c - d (7)
    addEdge(2, 5, 4);  // c - f (4)
    addEdge(2, 8, 2);  // c - i (2)
    
    addEdge(3, 4, 9);  // d - e (9)
    addEdge(3, 5, 14); // d - f (14)
    
    addEdge(4, 5, 10); // e - f (10)
    
    addEdge(5, 6, 2);  // f - g (2)
    
    addEdge(6, 7, 1);  // g - h (1)
    addEdge(6, 8, 6);  // g - i (6)
    
    addEdge(7, 8, 7);  // h - i (7)

    // Run Dijkstra from source 'a' (node 0)
    dijkstra(V, adj, 0);

    return 0;
}