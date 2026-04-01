#include<iostream>
#include<vector>
#include <algorithm>
#include <map>
#include <set>

using namespace std;

int cantBases, cantConexiones;
set<pair<int,int>> conexionesFragiles;

vector<int> estado;
vector<int> padres;
vector<int> niveles;
vector<int> nivel_minimo_alcanzado;
vector<set<int>> listaConexiones;


void dfs(int actual, int padre) {
    padres[actual] = padre;
    niveles[actual] = niveles[padre] + 1;
    nivel_minimo_alcanzado[actual] = niveles[actual];

    for (int conexion : listaConexiones[actual]) {
        if (padres[conexion] == -1) {
            dfs(conexion, actual);
            nivel_minimo_alcanzado[actual] = min(nivel_minimo_alcanzado[actual], nivel_minimo_alcanzado[conexion]);
            if (nivel_minimo_alcanzado[conexion] > niveles[actual]) {
                if(actual > conexion){
                    conexionesFragiles.insert({conexion, actual});
                }else{
                    conexionesFragiles.insert({actual, conexion});
                }
            }
        }
        else if (padres[actual] != conexion && niveles[conexion] < niveles[actual]) {
            nivel_minimo_alcanzado[actual] = min(nivel_minimo_alcanzado[actual], niveles[conexion]);
        }
    }
}

void conexionesImportantes(){
    conexionesFragiles.clear();
    for (int i = 0; i < cantBases; ++i) {
        set<int> conexionesActuales(listaConexiones[i]);
        for (int conexion: conexionesActuales){

            //Borro del grafo cierta arista
            listaConexiones[i].erase(conexion);
            listaConexiones[conexion].erase(i);

            //Me fijo si de esa manera me queda alguna otra frágil
            //Grafo sin la arista de antes
            padres.assign(cantBases, -1);
            nivel_minimo_alcanzado.assign(cantBases, -1);
            niveles.assign(cantBases, -1);
            dfs(i, -1);


            //Volver a insertar la arista que había borrado
            listaConexiones[i].insert(conexion);
            listaConexiones[conexion].insert(i);
        }
    }
}

int main(){
    int testCases;
    cin >> testCases;
    for (int i = 0; i < testCases; ++i) {
        cin >> cantBases >> cantConexiones;
        //Inicializo la lista de adyacencia para cada base
        estado.assign(cantBases, 0);
        padres.assign(cantBases, -1);
        niveles.assign(cantBases, -1);
        nivel_minimo_alcanzado.assign(cantBases, -1);
        listaConexiones.assign(cantBases, set<int>());
        conexionesFragiles.clear();

        //Inserto las conexiones para cada base
        for (int j = 0; j <cantConexiones ; ++j) {
            int nodo1, nodo2;
            cin >> nodo1 >> nodo2;
            listaConexiones[nodo1].insert(nodo2);
            listaConexiones[nodo2].insert(nodo1);
        }
        conexionesImportantes();
        cout << conexionesFragiles.size() << endl;

        for (pair<int,int> x : conexionesFragiles) {
            cout << x.first << " " << x.second << endl;
        }
    }
    return 0;
}
