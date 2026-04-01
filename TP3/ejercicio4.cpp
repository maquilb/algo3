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
vector<vector<int>> capacidadOriginal;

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
    return 0;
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

int optimo(int cantCompas){
    int c = 0; //c es la cantidad de objetos que lleva cada compa
    int low = 0;
    int high = 1e7;
    capacity = capacidadOriginal;
    int flujoActual;
    while( high-low > 1){
        c = (low + high) / 2;
        for (int i = 0; i < capacity.size(); ++i) {
            for (int j = 0; j < capacity[i].size(); ++j) {
                capacity[i][j] = capacidadOriginal[i][j]/c;
            }
        }
        flujoActual = maxflow(0, cantEsquinas - 1);
        if(flujoActual < cantCompas){
            high = c;
        } else if(flujoActual >= cantCompas) {
            low = c;
        }
    }
    return low*cantCompas;
}


int main() {
    int testCases;
    cin >> testCases;
    for (int i = 0; i < testCases; ++i) {

        cin >> cantEsquinas >> cantCalles >> cantCompas;

        // Inicializa lista de adyacencia y capacidades
        capacidadOriginal.assign(cantEsquinas, vector<int>(cantEsquinas, 0));
        adj.assign(cantEsquinas, vector<int>());

        for (int j = 0; j < cantCalles; ++j) {
            int inicio, final, capacidad;
            cin >> inicio >> final >> capacidad;
            capacidadOriginal[inicio - 1][final - 1] = capacidad;
            adj[inicio - 1].push_back(final - 1);
        }

        // Buscamos una cantidad óptima de objetos que tiene llevar cada compa
        int res = optimo(cantCompas);
        cout << res << endl;
    }
    return 0;
}
