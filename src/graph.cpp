#include "graph.h"

void Graph::addEdge(string u, string v) {
    // Edge direction: u -> v means u must be done before v
    adj[u].push_back(v);
    nodes.insert(u);
    nodes.insert(v);
    
    inDegree[v]++;
    if (inDegree.find(u) == inDegree.end()) inDegree[u] = 0;
}

// Kahn's Algorithm
vector<string> Graph::topologicalSort() {
    queue<string> q;
    vector<string> res;
    
    // Copy inDegree so we don't modify original
    auto deg = inDegree;

    for (auto node : nodes) {
        if (deg[node] == 0) q.push(node);
    }

    while (!q.empty()) {
        string curr = q.front(); q.pop();
        res.push_back(curr);

        for (string neighbor : adj[curr]) {
            deg[neighbor]--;
            if (deg[neighbor] == 0) q.push(neighbor);
        }
    }

    if (res.size() != nodes.size()) return {};
    return res;
}

// Detect cycles using DFS
bool Graph::hasCycle(vector<string>& cycleTrace) {
    unordered_set<string> visited;
    unordered_set<string> path;

    for (auto node : nodes) {
        if (visited.find(node) == visited.end()) {
            if (dfsCheck(node, visited, path, cycleTrace)) return true;
        }
    }
    return false;
}

bool Graph::dfsCheck(string u, unordered_set<string>& visited, unordered_set<string>& path, vector<string>& cycleTrace) {
    visited.insert(u);
    path.insert(u);
    cycleTrace.push_back(u);

    for (string v : adj[u]) {
        if (path.count(v)) {
            cycleTrace.push_back(v);
            return true;
        }
        if (visited.find(v) == visited.end()) {
            if (dfsCheck(v, visited, path, cycleTrace)) return true;
        }
    }

    path.erase(u);
    cycleTrace.pop_back();
    return false;
}

void Graph::debugPrint() {
    for (auto &p : adj) {
        cout << p.first << " -> ";
        for (auto &n : p.second) cout << n << " ";
        cout << endl;
    }
}
