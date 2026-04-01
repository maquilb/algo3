#include <iostream>
#include <vector>
#include <string>
#include <cstring>
using namespace std;

int tamanio;
vector<int> v;
float total;
long suma;
vector<float> sumas_parciales;
vector<vector<pair<bool, bool>>> memo;
vector<char> result;


void sumatoria(vector<int> &v){
    sumas_parciales[0] = 0;
    for (int i = 1; i < tamanio+1; ++i) {
        sumas_parciales[i] = sumas_parciales[i-1] + v[i-1];
    }
    return ;
}

// Armo la matriz con los valores de la entrada y en la otra dimensión pongo en los extremos la suma de todos con cada signo.

bool AFIP(int i, int k, int j){
    if (i == tamanio) {
        return (k == total);
    } else if (i != j){
        if (memo[i][(suma - 1) / 2 + k/100 + v[i]/100].first == false) {
            memo[i][(suma - 1) / 2 + k/100 + v[i]/100].first = true;
            bool pos = AFIP(i + 1, k + v[i], j);
            memo[i][(suma - 1) / 2 + k/100 + v[i]/100].second = pos;
        }
        if (memo[i][(suma - 1) / 2 + k/100 - v[i]/100].first == false) {
            memo[i][(suma - 1) / 2 + k/100 - v[i]/100].first = true;
            bool neg = AFIP(i + 1, k - v[i], j);
            memo[i][(suma - 1) / 2 + k/100 - v[i]/100].second = neg;
        }
        return (memo[i][(suma - 1) / 2 + k/100 + v[i]/100].second || memo[i][(suma - 1) / 2 + k/100 - v[i]/100].second);

    } else {
        return (AFIP(i + 1, k, j));
    }
}

//Volvemos a armar el resultado

void resultado(){
    for(int i = 0; i < tamanio; i++){

        memo.assign(tamanio, vector<pair<bool, bool>>(suma, make_pair(false, false)));

        bool pos = AFIP(0, v[i], i);
        bool neg = AFIP(0, -v[i], i);

        if (pos && neg){
            result[i] = '?';
        } else if (pos){
            result[i] = '+';
        } else if (neg){
            result[i] = '-';
        }
    }
}

int main() {
	int cant_ejemplos;
    cin >> cant_ejemplos;
	for (int j = 0; j < cant_ejemplos; j++){
		cin >> tamanio >> total;
        v.resize(tamanio);
		for (int i=0; i<tamanio; i++){
			int aux;
			cin >> aux;
			v[i] = aux;
		}
        sumas_parciales.resize(tamanio+1);
        sumatoria(v);
        suma = (2*sumas_parciales[tamanio]/100)+5;
        memo.assign(tamanio, vector<pair<bool, bool>>(suma, make_pair(false, false)));
        result.assign(tamanio, 'a');
		resultado();
        for (int i = 0; i < tamanio; i++){
			cout << result[i];
		}
		cout << endl;
	}

    return 0;
}
