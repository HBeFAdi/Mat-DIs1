#include <iostream>
#include <vector>
#include <cmath>

#define pb push_back

using namespace std;

bool CekPrima(int x){
    if (x <= 1) return false;
    for (int i = 2; i <= sqrt(x); i++){
        if (x % i == 0) return false;
    }
    return true;
}

int main (){
    while (true){
        int x; cin >> x;
        while (!CekPrima(x)){
            x++;
        }
        cout << x << endl;
    }
}