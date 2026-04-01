#include <iostream>
#include <vector>
#include <math.h>
#include <algorithm> 

using namespace std;

int cantPuestos,cantProvedurias;
vector<int> puestos;
vector<vector<int>> memo(100,vector<int>(100,-1));
vector<vector<pair<int, int>>> memoPuestos(100,vector<pair<int, int>> (100,make_pair(-1, -1)));


pair<int,int> costoMinimoUnPuesto(int i, int j){
    if(memoPuestos[i][j] == make_pair(-1, -1)) {
        int minXPuesto = 1e9;
        int provActual;
        for (int a = i; a <= j; a++) {
            int sumaCosto = 0;
            for (int b = i; b <= j; b++) {
                sumaCosto += abs(puestos[a] - puestos[b]);
            }
            if (sumaCosto < minXPuesto) {
                minXPuesto = sumaCosto;
                provActual = puestos[a];
            }
        }
        memoPuestos[i][j] = make_pair(minXPuesto, provActual);
    }
    return memoPuestos[i][j];

}


int costoMinimoTotal(int i, int k){
    if(i >= cantPuestos) return 0;
    if(k == 0) return 1e9;

    if(memo[i][k] == -1){
        int minGeneral = 1e9;
        for (int j1 = i; j1 < cantPuestos; j1++){
                int minPuestoActual = costoMinimoUnPuesto(i,j1).first+costoMinimoTotal(j1+1,k-1);
                if( minPuestoActual < minGeneral){
                    minGeneral = minPuestoActual;
                }
        }
        memo[i][k] = minGeneral;
    }
    return memo[i][k];
}

vector<int> devolverProvedurias(int cantProvedurias){
    vector<int> provedurias;
    int i = 0;
    for (int j = 0; j < cantProvedurias; ++j) {
        int minGeneral = 1e9;
        int proveduriaActual;
        int jMin;
        for (int j1 = i; j1 < cantPuestos; j1++){
            int minPuestoActual = costoMinimoUnPuesto(i,j1).first +costoMinimoTotal(j1+1,cantProvedurias-j-1);
            if( minPuestoActual < minGeneral){
                minGeneral = minPuestoActual;
                proveduriaActual = costoMinimoUnPuesto(i,j1).second;
                jMin = j1;
            }
        }
        i = jMin+1;
        provedurias.push_back(proveduriaActual);
    }
    return provedurias;
}

int main(){
    int casosTest;
    cin >> casosTest;
    for (int a = 0; a < casosTest; ++a) {
        cin >> cantPuestos;
        cin >> cantProvedurias;
        for(int i = 0; i < cantPuestos; i++){
            int j;
            cin >> j;
            puestos.push_back(j);
        }
        int minimoValor = costoMinimoTotal(0, cantProvedurias);
        cout << minimoValor << endl;
        vector<int> solucion = devolverProvedurias(cantProvedurias);
        for (int i = 0; i < cantProvedurias; ++i) {
            cout << solucion[i] << " ";
        }
        cout << endl;
        
        puestos.clear();
        for (int i = 0; i < 100; ++i) {
            for (int j = 0; j < 100; ++j) {
                memo[i][j] = -1;
                memoPuestos[i][j] = make_pair(-1,-1);
            }
        }
    }
    return 0;
}
