#include <iostream>
#include <algorithm>
#include <map>
#include <list>
#include <queue>
#include <set>

using namespace std;
int cantSalones, cantPasadizos;

vector<vector<list<pair<int, int>>>> listaAdyacencia;

vector<vector<int>> visitados;
vector<vector<int>> discovery;

int INF = 1e9;

int obtenerCaminoMinimo(pair<int, int> source){
    //Responde la distancia mínima para el último nodo en el nivel 0, 1, 2 y 3;
    //Mis llegadas van a ser (cantSalones,0)
    visitados.assign(4, vector<int>((cantSalones), 0));
    discovery.assign(4, vector<int>((cantSalones), INF));

    visitados[source.first][source.second] = 1;
    discovery[source.first][source.second] = 1;
    queue<pair<int, int> > q;
    q.push(source);
    while (!q.empty()) {
        pair<int, int> u = q.front();
        q.pop();
        for (pair<int, int> v : listaAdyacencia[u.first][u.second]) {
            if (visitados[v.first][v.second] == 0){
                visitados[v.first][v.second] = 1;
                discovery[v.first][v.second] = discovery[u.first][u.second] + 1;
                q.push(v);
            }
        }
        visitados[u.first][u.second] = 2;
    }
    //La idea es sumarle la cantidad de niveles que subió
    set<int> res = {discovery[0][cantSalones-1], discovery[1][cantSalones-1] + 1, discovery[2][cantSalones-1] + 2, discovery[3][cantSalones-1] + 3};
    return *res.begin();
}

int main(){
    int testCases;
    cin >> testCases;
    for (int i = 0; i < testCases; ++i) {

        cin >> cantSalones >> cantPasadizos;
        vector<vector<int>> pasadizos(cantSalones);
        pasadizos.assign(cantSalones, {});
        for (int j = 0; j < cantPasadizos; ++j) {
            int inicio, final;
            cin >> inicio >> final;
            pasadizos[inicio-1].push_back(final-1);
        }

        //Inicializo la lista de adyacencia para cada salón en los cuatro niveles
        listaAdyacencia.assign(4, vector<list<pair<int, int>>> (cantSalones , list<pair<int, int>>{}));

        for (int j = 0; j < cantSalones-1; ++j) {
            //Inserto las conexiones para cada salón
            for (int k = 0; k < 4; ++k) {
                listaAdyacencia[k][j].push_front({k, j+1});
            }
            //Agrego los pasadizos si existen en los niveles inferiores
            for (auto x: pasadizos[j]) {
                for (int k = 0; k < 3; ++k) {
                    listaAdyacencia[k][j].push_front({k+1, x});
                }
            }
        }
        //Corremos BFS
        int res = obtenerCaminoMinimo({0,0});
        cout << res <<endl;
    }
    return 0;
}

