#include <iostream>
#include <vector>
#include <set>
#include<cmath>

using namespace std;
const int MOD = 1e9+7;

float relation(float Coeficiente, float Minuto){
    return Coeficiente/Minuto;
}

void CoeficienteXMinuto(vector<pair<int,int>>& est){
    set<pair<float,int>> aux;
    vector<pair<int,int>> auxVector;
    for(int i = 0 ; i < est.size() ; i++){
        aux.insert(make_pair(relation(est[i].first,est[i].second),i));
    }
    for(auto i : aux){
        auxVector.push_back(est[i.second]);
    }
    est = auxVector;
};

long long minSum(vector<pair<int,int>>& est){
    CoeficienteXMinuto(est);
    long long res = est[0].first*est[0].second;
    long long sumaTiempos = est[0].first;
    for(int i = 0;  i < est.size()-1;  i++){
        sumaTiempos += est[i+1].first;
        res += (sumaTiempos)*est[i+1].second;
    }
    return res % MOD ;
}


int main() {
    int test, num;
    cin >> test ;
    for(int k = 0 ; k < test ;k++){
        cin >> num ;
        vector<pair<int, int>> estudiantes(num);
        for(int i = 0; i<num ; i++){
            cin >> estudiantes[i].first ;
        }
        for(int j = 0; j<num ; j++){
            cin >> estudiantes[j].second ;
        }
        cout << minSum(estudiantes) << endl;
    }


    return 0;
}
