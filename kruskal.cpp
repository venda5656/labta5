
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

// Функції для Union-Find
int findParent(int v, vector<int>& parent) {
    if (parent[v] == v) return v;
    return parent[v] = findParent(parent[v], parent);
}

void unionSet(int a, int b, vector<int>& parent, vector<int>& rank) {
    a = findParent(a, parent);
    b = findParent(b, parent);
    if (a != b) {
        if (rank[a] < rank[b]) swap(a,b);
        parent[b] = a;
        if (rank[a] == rank[b]) rank[a]++;
    }
}

int main() {
    vector<Edge> edges = {
        {6,8,1}, {1,2,2}, {5,6,3}, {4,6,4}, {1,4,5},
        {3,6,5}, {1,5,6}, {2,5,6}, {3,8,6}, {7,8,6},
        {1,3,7}, {4,3,7}, {3,7,9}, {1,7,10}
    };

    // перенумерація 1→0
    for (auto &e : edges) {
        e.u--; e.v--;
    }

    // сортування ребер за вагою
    sort(edges.begin(), edges.end(), [](Edge a, Edge b){
        return a.w < b.w;
    });

    vector<int> parent(8), rank(8,0);
    for (int i = 0; i < 8; i++) parent[i] = i;

    cout << "Edge : Weight\n";

    int edges_used = 0;
    for (auto e : edges) {
        if (edges_used == 7) break;

        int pu = findParent(e.u, parent);
        int pv = findParent(e.v, parent);

        if (pu != pv) {
            cout << e.u+1 << " - " << e.v+1 << " : " << e.w << endl;
            unionSet(e.u, e.v, parent, rank);
            edges_used++;
        }
    }
    return 0;
} 
