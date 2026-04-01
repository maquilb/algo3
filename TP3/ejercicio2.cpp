#include<iostream>
#include<vector>
#include <list>
#include <algorithm>
#include <set>

using namespace std;

vector<vector<int>> matrizAdyacencia;
vector<vector<int>> res;
int INF = 1e9;

bool distancias( vector<vector<int>>& w){

    for(int k = 0; k < w.size(); k++){
        for(int i = 0; i < w.size(); i++){
            res[i][i] = 0;
            for(int j = 0; j < i ;j++) {
                if (k != i && k != j){
                    if (w[i][j] > w[i][k] + w[k][j]) {
                        cout << "IMPOSIBLE" << endl;
                        return false;
                    }else if (w[i][j] == w[i][k] + w[k][j]){
                        res[i][j] = INF;
                        res[j][i] = INF;
                    }
                }
            }
        }
    }
    return true;
}

vector<vector<int>> floyd( vector<vector<int>>& w){

    for(int k = 0; k < w.size(); k++) {
        for (int i = 0; i < w.size(); i++) {
            for (int j = 0; j <= i; j++) {
                if (k != i && k != j) {

                    res[i][j] = min(res[i][j], res[i][k] + res[k][j]);
                    res[j][i] = res[i][j];


                }
            }
        }
    }
    return res;
}

int main() {
    int testCases;
    cin >> testCases;
    for (int i = 0; i < testCases; ++i) {
        int dimensionMatriz;
        cin >> dimensionMatriz;

        //Inicializo la lista de adyacencia para cada salón en los cuatro niveles
        matrizAdyacencia.assign(dimensionMatriz, vector<int>(dimensionMatriz));
        res.assign(matrizAdyacencia.size(), vector<int>(matrizAdyacencia[0].size(), 1));

        //Inserto las conexiones para cada salón
        for (int j = 0; j < dimensionMatriz; ++j) {
            matrizAdyacencia[j][j] = 0;
            for (int k = 0; k < j; ++k) {
                cin >> matrizAdyacencia[j][k];
                matrizAdyacencia[k][j] = matrizAdyacencia[j][k];
            }
        }


        //Corremos Floyd para chequear si las latencias que nos dieron son válidas
        bool posible = distancias(matrizAdyacencia);
        if (posible) {
            cout << "POSIBLE" << endl;
            res = floyd(res);
            for (int i = 0; i < res.size(); i++) {
                for (int j = 0; j < res[i].size(); j++) {
                    cout << res[i][j] << " ";
                }
                cout << endl;
            }

        }
    }
    return 0;
}
