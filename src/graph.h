#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>

using namespace std;

class Graph {
private:
    // Adj list: "Task A" -> ["Task B", "Task C"] (A must be done before B and C)
    unordered_map<string, vector<string>> adj;
    unordered_map<string, int> inDegree;
    unordered_set<string> nodes;

    // DFS helper for cycle detection
    bool dfsCheck(string u, unordered_set<string>& visited, unordered_set<string>& path, vector<string>& cycleTrace);

public:
    void addEdge(string u, string v);
    
    // The main algorithms
    vector<string> topologicalSort(); // Kahn's Algo
    bool hasCycle(vector<string>& cycleTrace); // DFS detection
    
    void debugPrint();
};

#endif
