#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class G {
    public:
        int numVertices;
        int numEdges;
        vector<vector<pair<int, int>>> adj;
        vector<int> mark;

    public:
        G(int n, int e){
            numVertices = n;
            numEdges = e;
            adj.assign(n + 1, vector<pair<int, int>>());
            mark.assign(n + 1, 0);
        }

        int n() { return numVertices; }

        void setEdge(int u, int v, int w){
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
            numEdges++;
        }

        void setMark(int v, int val){
            mark[v] = val;
        }

        int getMark(int v){
            return mark[v];
        }

        void Prim(int s, vector<int>& D, vector<int>& parent) {
            int INF = 1e9;
            D.assign(numVertices + 1, INF);
            parent.assign(numVertices + 1, -1);

            for (int i = 0; i <= numVertices; ++i) setMark(i, 0);

            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

            D[s] = 0;
            pq.push({0, s});

            while (!pq.empty()) {
                int v = pq.top().second;
                pq.pop();

                if (getMark(v) == 1) continue;
                setMark(v, 1);

                for (auto &edge : adj[v]) {
                    int w = edge.first;
                    int peso = edge.second;

                    if (getMark(w) == 0 && peso < D[w]) {
                        D[w] = peso;
                        parent[w] = v;
                        pq.push({D[w], w});
                    }
                }
            }
        }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int c, o;
    cin >> c >> o;

    G g(c, 0);

    for (int i = 0; i < o; ++i) {
        int u, v, p;
        cin >> u >> v >> p;
        g.setEdge(u, v, p);
    }

    vector<int> D, parent;
    g.Prim(0, D, parent);

    long long total = 0;
    int INF = 1e9;
    for (int i = 0; i < c; ++i) {
        if (D[i] != INF) {
            total += D[i];
        }
    }

    cout << total << "\n";
}