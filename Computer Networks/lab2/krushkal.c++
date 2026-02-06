#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Helper to print node numbers as characters (0='a', 1='b', etc.)
char getNodeName(int i) {
    return 'a' + i;
}

struct Edge {
    int u, v, weight;
    // Sort operator: smallest weight first
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

// Disjoint Set Union (DSU) for cycle detection
struct DSU {
    vector<int> parent;
    DSU(int n) {
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) parent[root_i] = root_j;
    }
};

void kruskalsMST(int V, vector<Edge>& edges) {
    int mst_cost = 0;
    vector<Edge> mst_edges;

    // 1. Sort all edges
    sort(edges.begin(), edges.end());

    DSU dsu(V);

    // 2. Iterate and add if no cycle
    for (const auto& edge : edges) {
        if (dsu.find(edge.u) != dsu.find(edge.v)) {
            dsu.unite(edge.u, edge.v);
            mst_cost += edge.weight;
            mst_edges.push_back(edge);
        }
    }

    cout << "--- Kruskal's Algorithm Output ---" << endl;
    cout << "Total Cost: " << mst_cost << endl;
    cout << "Selected Edges:" << endl;
    for (const auto& e : mst_edges) {
        cout << getNodeName(e.u) << " - " << getNodeName(e.v) 
             << " (Weight: " << e.weight << ")" << endl;
    }
}

int main() {
    int V = 9; // Nodes a-i
    vector<Edge> edges;

    // Adding edges from the image
    edges.push_back({0, 1, 4});  // a-b
    edges.push_back({0, 7, 8});  // a-h
    edges.push_back({1, 2, 8});  // b-c
    edges.push_back({1, 7, 11}); // b-h
    edges.push_back({7, 8, 7});  // h-i
    edges.push_back({7, 6, 1});  // h-g
    edges.push_back({8, 2, 2});  // i-c
    edges.push_back({8, 6, 6});  // i-g
    edges.push_back({2, 3, 7});  // c-d
    edges.push_back({2, 5, 4});  // c-f
    edges.push_back({6, 5, 2});  // g-f
    edges.push_back({3, 4, 9});  // d-e
    edges.push_back({3, 5, 14}); // d-f
    edges.push_back({5, 4, 10}); // f-e

    kruskalsMST(V, edges);
    return 0;
}