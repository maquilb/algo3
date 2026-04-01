#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
using namespace std;

const double EPSILON = 1e-4;
const double LIMITE = 1e7;

struct arista {
    double val;
    int act;
    int ady;
    int distancia;
    int repetidores;
    bool operator<(const arista& other) const {
        return this->val < other.val;
    }
};

struct DSU {
    vector<int> padre;
    vector<int> tamano;

    DSU(int n) : padre(n), tamano(n, 1) {
        for (int v = 0; v < n; v++) padre[v] = v;
    }

    int find(int v) {
        while (v != padre[v]) {
            v = padre[v];
        }
        return v;
    }

    void unite(int u, int v) {
        u = find(u);
        v = find(v);
        if (u != v) {
            if (tamano[u] < tamano[v]) {
                swap(u, v);
            }
            padre[v] = u;
            tamano[u] += tamano[v];
        }
    }
};

pair<int, int> kruskal(vector<arista>& todasLasAristas, int n) {
    int rep = 0;
    int dis = 0;
    DSU dsu(n);
    
    sort(todasLasAristas.begin(), todasLasAristas.end());
    int aristas = 0;

    for(auto a : todasLasAristas){
        int u = a.act; 
        int v = a.ady; 
  
        int set_u = dsu.find(u); 
        int set_v = dsu.find(v); 
   
        if (set_u != set_v) {  
            
            rep += a.repetidores;
            dis += a.distancia; 
  
            dsu.unite(u, v);

            aristas++;
        }
        
        if(aristas == n-1) break;
    } 
    return {dis, rep};
}

void modificarPeso(vector<arista>& grafoActual, double c) {
    for (int i = 0; i < grafoActual.size(); i++) {
        arista& a = grafoActual[i];
        a.val = (c * a.repetidores) - a.distancia;
    }
}

pair<int, int> optimo(vector<arista> grafo, int n) {
    double low = 0;
    double high = LIMITE;
    vector<arista> grafoActual = grafo;
    pair<int, int> res;

    while (high - low > EPSILON) {
        double mid = (low + high) / 2;
        modificarPeso(grafoActual, mid);
        pair<int, int> resAux = kruskal(grafoActual, n);
        double optActual = static_cast<double>(resAux.first) / static_cast<double>(resAux.second);

        if (mid <= optActual) {
            res = resAux;
            low = mid;
        } else {
            high = mid;
        }
    }
    return res;
}

int main() {
    int testCases;
    cin >> testCases;
    while (testCases--) {
        int n, m;
        cin >> n >> m;
        vector<arista> grafo(n);

        while (m--) {
            int u, v, d, r;
            cin >> u >> v >> d >> r;
            arista newArista = {0, u, v, d, r};
            grafo.push_back(newArista);
        }
        pair<int, int> res = optimo(grafo, n);
        cout << res.first << " " << res.second << endl;
    }
    return 0;
}
