#include <iostream>
#include <vector>

using namespace std;
int INF = 1e9;
int cantFilas, cantColumnas;

vector<vector<char>> caminito;
int longitudMinimo, longitudMaximo, longitudActual;

int proxFila(int filaActual, char dir){
    switch (dir) {
        case 'N':
            return filaActual -1;
        case 'S':
            return filaActual +1;
        case 'E':
            return filaActual;
        case 'O':
            return filaActual;
    }
}

int proxColumna(int columnaActual, char dir){
    switch (dir) {
        case 'N':
            return columnaActual;
        case 'S':
            return columnaActual;
        case 'E':
            return columnaActual+1;
        case 'O':
            return columnaActual-1;
    }
}

char dirOpuesta(char dir){
    switch (dir) {
        case 'N':
            return 'S';
        case 'S':
            return 'N';
        case 'E':
            return 'O';
        case 'O':
            return 'E';
    }
}

bool valida(int proximaFila, int proximaColumna, char dirOpuesta){
    bool valida = true;
    if(0 > proximaFila || proximaFila >= cantFilas){
        valida = false;
    }else if (0 > proximaColumna || proximaColumna >= cantColumnas){
        valida = false;
    } else if(caminito[proximaFila][proximaColumna] == '#'){
        valida = false;
    }else if(0 == proximaColumna && dirOpuesta == 'S'){
        valida = false;
    }else if(cantColumnas-1 == proximaColumna && dirOpuesta == 'S'){
        valida = false;
    }else if(0 == proximaFila && dirOpuesta == 'E'){
        valida = false;
    }else if(0 == cantFilas-1 && dirOpuesta == 'E'){
        valida = false;
    }
    return valida;
}

vector<char> direccionesPosibles(int filaActual, int columnaActual, char dirAnterior){
    switch (dirAnterior) {
        case 'N':
            switch (caminito[filaActual][columnaActual]) {
                case '+':
                    return vector<char> {'S', 'O', 'E'};
                case 'L':
                    return vector<char> {'O', 'E'};
                case 'I':
                    return vector<char> {'S'};
            }
        case 'S':
            switch (caminito[filaActual][columnaActual]) {
                case '+':
                    return vector<char> {'N', 'O', 'E'};
                case 'L':
                    return vector<char> {'O', 'E'};
                case 'I':
                    return vector<char> {'N'};
            }
        case 'E':
            switch (caminito[filaActual][columnaActual]) {
                case '+':
                    return vector<char> {'S', 'O', 'N'};
                case 'L':
                    return vector<char> {'N', 'S'};
                case 'I':
                    return vector<char> {'O'};
            }
        case 'O':
            switch (caminito[filaActual][columnaActual]) {
                case '+':
                    return vector<char> {'S', 'E', 'N'};
                case 'L':
                    return vector<char> {'N', 'S'};
                case 'I':
                    return vector<char> {'E'};
            }
    }
}

bool caminoPosible(char dirAnterior, int filaActual, int columnaActual){
    if (filaActual == cantFilas - 1 && columnaActual == cantColumnas - 1){
        longitudMinimo = min(longitudActual, longitudMinimo);
        longitudMaximo = max(longitudActual, longitudMaximo);
        return true;
    }else{
        vector<char> dirPosibles = direccionesPosibles( filaActual, columnaActual, dirAnterior);
        bool posible = false;
        char figuritaAnterior = caminito[filaActual][columnaActual];
        caminito[filaActual][columnaActual] = '#';
        for(char dir: dirPosibles){
            longitudActual++;
            int proximaFila = proxFila(filaActual, dir);
            int proximaColumna = proxColumna(columnaActual, dir);
            if(valida(proximaFila, proximaColumna, dirOpuesta(dir))) {
                posible = caminoPosible(dirOpuesta(dir), proximaFila , proximaColumna) || posible;
            }
            longitudActual--;
        }
        caminito[filaActual][columnaActual] = figuritaAnterior;
        return posible;
    }

}

int main() {
    int casosTest;
    cin >> casosTest;
    for (int i = 0; i < casosTest; ++i) {
        cin >> cantFilas >> cantColumnas;
        vector<char> hashtags(cantColumnas,'#');
        caminito = vector<vector<char>>(cantFilas,hashtags);
        for (int j = 0; j < cantFilas; ++j) {
            for (int k = 0; k < cantColumnas; ++k) {
                cin >> caminito[j][k];
            }
        }
        longitudMinimo = INF;
        longitudMaximo = -INF;
        bool esPosible = caminoPosible('N', 0, 0);
        esPosible = caminoPosible('O', 0, 0) || esPosible;
        if(esPosible){
            cout << "POSIBLE" << endl;
            cout << longitudMinimo << " " << longitudMaximo<< endl;
        } else {
            cout << "IMPOSIBLE" << endl;
        }


    }
    return 0;
}
