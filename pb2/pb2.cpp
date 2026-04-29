#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <string>

using namespace std;

const int INF = 1e9;

struct Arc {
    int u, v, w, w_nou;
};

struct NodDist {
    int d, u;
    bool operator>(const NodDist& alt) const { return d > alt.d; }
};

bool bellman_ford(int V, const vector<Arc>& arce_extins, vector<int>& h) {
    h.assign(V + 1, INF);
    h[V] = 0;
    for (int i = 0; i <= V; ++i) {
        bool schimbare = false;
        for (const auto& arc : arce_extins) {
            if (h[arc.u] != INF && h[arc.u] + arc.w < h[arc.v]) {
                h[arc.v] = h[arc.u] + arc.w;
                schimbare = true;
            }
        }
        if (!schimbare) break;
        if (i == V) return false; // Detectie circuit negativ
    }
    return true;
}

vector<int> dijkstra(int V, int s, const vector<vector<pair<int, int>>>& adj) {
    vector<int> dist(V, INF);
    dist[s] = 0;
    priority_queue<NodDist, vector<NodDist>, greater<NodDist>> pq;
    pq.push({ 0, s });
    while (!pq.empty()) {
        int d = pq.top().d;
        int u = pq.top().u;
        pq.pop();
        if (d > dist[u]) continue;
        for (auto& vec : adj[u]) {
            if (dist[u] + vec.second < dist[vec.first]) {
                dist[vec.first] = dist[u] + vec.second;
                pq.push({ dist[vec.first], vec.first });
            }
        }
    }
    return dist;
}

int main(int argc, char* argv[]) {
    string inName = (argc > 1) ? argv[1] : "intrare2.txt";
    string outName = (argc > 2) ? argv[2] : "iesire2.txt";

    ifstream fin(inName);
    ofstream fout(outName);

    if (!fin) return 1;

    int V, E;
    fin >> V >> E;
    vector<Arc> arce(E);
    vector<Arc> arce_extins;
    for (int i = 0; i < E; ++i) {
        fin >> arce[i].u >> arce[i].v >> arce[i].w;
        arce_extins.push_back(arce[i]);
    }

    for (int i = 0; i < V; ++i) arce_extins.push_back({ V, i, 0, 0 });

    vector<int> h;
    if (!bellman_ford(V, arce_extins, h)) {
        fout << -1 << endl;
        return 0;
    }

    vector<vector<pair<int, int>>> adj(V);
    for (int i = 0; i < E; ++i) {
        arce[i].w_nou = arce[i].w + h[arce[i].u] - h[arce[i].v];
        adj[arce[i].u].push_back({ arce[i].v, arce[i].w_nou });
    }

    sort(arce.begin(), arce.end(), [](const Arc& a, const Arc& b) {
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
        });

    for (const auto& a : arce) fout << a.u << " " << a.v << " " << a.w_nou << "\n";

    for (int i = 0; i < V; ++i) {
        vector<int> d_hat = dijkstra(V, i, adj);
        for (int j = 0; j < V; ++j) {
            if (d_hat[j] == INF) fout << "INF";
            else fout << d_hat[j] - h[i] + h[j];
            if (j < V - 1) fout << " ";
        }
        fout << "\n";
    }

    fin.close(); fout.close();
    return 0;
}