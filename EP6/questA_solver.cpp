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

        void Dijkstra(int s, vector<long long>& d, vector<int>& parent){
            const long long INF = (long long)1e18;
            d.assign(numVertices + 1, INF);
            parent.assign(numVertices + 1, -1);

            for (int i = 0; i <= numVertices; ++i) setMark(i, 0);

            priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;

            d[s] = 0;
            pq.push({0, s});

            while (!pq.empty()){
                pair<long long,int> top = pq.top(); pq.pop();
                long long dist_v = top.first;
                int v = top.second;

                if (dist_v > d[v]) {

                } else {
                    setMark(v, 1);
                    for (auto &edge : adj[v]){
                        int w = edge.first;
                        int peso = edge.second;
                        long long nd = d[v] + (long long)peso;
                        if (d[w] > nd){
                            d[w] = nd;
                            parent[w] = v;
                            pq.push({d[w], w});
                        }
                    }
                }
            }
        }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    G g(n, m);
    for (int i = 0; i < m; ++i){
        int a, b, w;
        cin >> a >> b >> w;
        g.setEdge(a, b, w);
    }

    vector<long long> dist;
    vector<int> parent;
    g.Dijkstra(1, dist, parent);

    const long long INF = (long long)1e18;
    if (dist[n] >= INF){
        cout << -1 << "\n";
        return 0;
    }

    vector<int> path;
    int cur = n;
    while (cur != -1){
        path.push_back(cur);
        cur = parent[cur];
    }

    for (int i = (int)path.size() - 1; i >= 0; --i){
        cout << path[i];
        if (i > 0) cout << " ";
    }
    cout << "\n";
}