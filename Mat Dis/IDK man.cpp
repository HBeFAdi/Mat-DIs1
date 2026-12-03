#include <iostream>
#include <cmath>

using namespace std;

bool prime(int &a){
    bool cond = true;
    if (a <= 1) cond = false;
    else {
        for (int i = 2; i <= sqrt(a); i++){
            if (a % i == 0) cond = false;
        }
    }
    return cond;
}

int main(){
    while (true){
        int a; cin >> a;
        if (prime(a)) cout << "prime\n";
        else cout << "not prime\n";
    }
}