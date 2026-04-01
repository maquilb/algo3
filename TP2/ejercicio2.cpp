#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <queue>

using namespace std;

int INF = 1e9;
int cantEsquinas, cantCalles, cantCompas;

vector<vector<int>> capacity;
vector<vector<int>> adj;

int bfs(int s, int t, vector<int>& parent) {
    fill(parent.begin(), parent.end(), -1);
    parent[s] = -2;
    queue<pair<int, int>> q;
    q.push({s, INF});

    while (!q.empty()) {
        int cur = q.front().first;
        int flow = q.front().second;
        q.pop();

        for (int next : adj[cur]) {
            if (parent[next] == -1 && capacity[cur][next]) {
                parent[next] = cur;
                int new_flow = min(flow, capacity[cur][next]);
                if (next == t)
                    return new_flow;
                q.push({next, new_flow});
            }
        }
    }
}

int maxflow(int s, int t) {
    int flow = 0;
    vector<int> parent(cantEsquinas);
    int new_flow;

    while (new_flow = bfs(s, t, parent)) {
        flow += new_flow;
        int cur = t;
        while (cur != s) {
            int prev = parent[cur];
            capacity[prev][cur] -= new_flow;
            capacity[cur][prev] += new_flow;
            cur = prev;
        }
    }

    return flow;
}

int main() {
    int testCases;
    cin >> testCases;
    for (int i = 0; i < testCases; ++i) {

        cin >> cantEsquinas >> cantCalles >> cantCompas;

        // Inicializa lista de adyacencia y capacidades
        capacity.assign(cantEsquinas, vector<int>(cantEsquinas, 0));
        adj.assign(cantEsquinas, vector<int>());

        for (int j = 0; j < cantCalles; ++j) {
            int inicio, final, capacidad;
            cin >> inicio >> final >> capacidad;
            capacity[inicio - 1][final - 1] = capacidad - (capacidad%cantCompas);

            adj[inicio - 1].push_back(final - 1);
        }

        // Corremos Edmonds-Karp
        int res = maxflow(0, cantEsquinas-1);
        cout << res << endl;
    }
    return 0;
}
