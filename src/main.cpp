#include "graph.h"
#include <fstream>
#include <sstream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: ./resolver tasks.txt" << endl;
        return 1;
    }

    Graph g;
    string filename = argv[1];
    ifstream file(filename);
    
    if (!file.is_open()) {
        cout << "Error opening file." << endl;
        return 1;
    }

    string line, task, dep;
    // File format: [Task] [Dependency]
    while (getline(file, line)) {
        stringstream ss(line);
        ss >> task >> dep;
        if(!task.empty() && !dep.empty())
            g.addEdge(dep, task);
    }

    cout << "Resolving dependencies..." << endl;
    vector<string> order = g.topologicalSort();

    if (!order.empty()) {
        cout << "Build Order:" << endl;
        for (int i = 0; i < order.size(); i++) {
            cout << i+1 << ". " << order[i] << endl;
        }
    } else {
        cout << "Error: Circular dependency detected!" << endl;
        vector<string> trace;
        if (g.hasCycle(trace)) {
            cout << "Cycle: ";
            for(auto &t : trace) cout << t << " -> ";
            cout << "DEADLOCK" << endl;
        }
    }

    return 0;
}
