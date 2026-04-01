#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
#include <queue>

using namespace std;

vector<vector<int>> capacity;
vector<vector<int>> adj;
vector<vector<int>> tablero;

int cantNodosColumna, cantNodosFila;
vector<vector<pair<int, int>>> nodosColumnasYFilas;

void capacidadDeSOut(vector<vector<int>>&tablero, int fila){
    bool rota = false;
    int i = 0;
    while (i < tablero.size()){
        if (tablero[fila][i] == 0){
            cantNodosFila++;
            nodosColumnasYFilas[fila][i].first = cantNodosFila;
            while (!rota && i < tablero.size()-1){
                i++;
                rota = tablero[fila][i];
                if (!rota){
                    nodosColumnasYFilas[fila][i].first = cantNodosFila;
                }
            }
        }

        i++;
        rota = false;
    }
}
void capacidadDeTIn(vector<vector<int>>&tablero, int columna){
    bool rota = false;
    int i = 0;
    while (i < tablero.size()){
        if (tablero[i][columna] == 0){
            cantNodosColumna++;
            nodosColumnasYFilas[i][columna].second = cantNodosColumna;
            while (!rota && i < tablero.size()-1){
                i++;
                rota = tablero[i][columna];
                if (!rota){
                    nodosColumnasYFilas[i][columna].second = cantNodosColumna;
                }
            }
        }

        i++;
        rota = false;
    }
}


int bfs(int source, int sink, vector<int>& parents){
    fill(parents.begin(),parents.end(),-1);
    parents[source] = -2;
    queue<pair<int,int>> q;
    q.push({source, 1e9});
    while(!q.empty()){
        int actual = q.front().first;
        int flujo = q.front().second;
        q.pop();
        for ( int siguiente : adj[actual]) {
            if(parents[siguiente] == -1 && capacity[actual][siguiente]){
                parents[siguiente] = actual;
                int new_flujo = min(flujo, capacity[actual][siguiente]);
                if(siguiente == sink){
                    return new_flujo;
                }
                q.push({siguiente, new_flujo});
            }
        }
    }
    return 0;
}

int flujoMaximo(int source, int sink, int cantNodos){
    int flow = 0;
    vector<int> parents(cantNodos);
    int new_flow;
    while(new_flow = bfs(source, sink, parents)){
        flow += new_flow;
        int actual = sink;
        while(actual != source){
            int anterior = parents[actual];
            capacity[anterior][actual] -= new_flow;
            capacity[actual][anterior] += new_flow;
            actual = anterior;
        }
    }
    return flow;
}

int main() {
    int testCases;
    cin >> testCases;
    while(testCases--) {
        int dimension;
        cin >> dimension;
        // Inicializa matriz de adyacencia y capacidades
        tablero.assign(dimension, vector<int>(dimension));
        for (int j = 0; j < dimension; ++j) {
            for(int i = 0; i < dimension; ++i){
                cin >> tablero[j][i];
            }
        }
        
     
        nodosColumnasYFilas.assign(dimension, vector<pair<int, int>>(dimension, {-1, -1}));
        cantNodosColumna = 0, cantNodosFila = 0;
        
        //Creamos la cantidad de nodos de filas y columnas necesarias según la cantidad de casilleros rotos
        for (int i = 0; i < dimension ; ++i) {
            capacidadDeSOut(tablero,i);
            capacidadDeTIn(tablero,i);
        }

    
        int cantNodos = 2 + cantNodosFila + cantNodosColumna;

        //Ahora, con la cantidad de nodos correcta
        capacity.assign(cantNodos, vector<int>(cantNodos, 0));
        adj.assign(cantNodos, vector<int>());
        int source = 0;
        int sink = cantNodos-1;
        int fila = 0;

        for (int i = 1; i <= cantNodosFila ; ++i) {
            //Unimos s al nodo de la fila
            capacity[source][i] = 1;
            adj[source].push_back(i);
            adj[i].push_back(source);
        }
        //A cada nodo fila, lo matcheamos con el intervalo del tablero que le corresponde y lo unimos con todas esas columnas
    
        for (int i = 0; i < dimension; ++i) {
            for (int j = 0; j < dimension; j++){
                if(tablero[i][j] != 1){
                    int n_fila, n_columna;
                    n_fila = nodosColumnasYFilas[i][j].first;
                    n_columna = nodosColumnasYFilas[i][j].second + cantNodosFila;
                    capacity[n_fila][n_columna] = 1;
                    adj[n_fila].push_back(n_columna);
                    adj[n_columna].push_back(n_fila);
                }
            }
        }

        //Agrego todas las aristas desde las columnas hasta t
        for (int i = 0; i < cantNodosColumna; ++i){
            capacity[i + cantNodosFila + 1][sink] = 1;
            adj[i + cantNodosFila + 1].push_back(sink);
            adj[sink].push_back(i + cantNodosFila + 1);
        }

        int res = flujoMaximo(source, sink, cantNodos);

        cout << res << endl;

    }
    return 0;
}

