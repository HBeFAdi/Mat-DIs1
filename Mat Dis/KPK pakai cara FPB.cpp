#include <iostream>
#include <vector>

#define ll long long

using namespace std;

ll fpb(ll a, ll b){
    while(b != 0){
        ll sisa = a % b;
        a = b;
        b = sisa;
    }
    return a;
}

ll kpk(ll a, ll b){
    ll hasil = a / fpb(a,b) * b;
    if (hasil > 2147483648LL) return 2147483648LL;
    else return hasil;
}

int main (){
    int n;
    do {
        cout << "Masukkan jumlah penyebut : "; cin >> n;
    } while (n < 2 || n > 3);

    vector<int> penyebut(n);
    for (int i = 0; i < n; i++) {
        do {
            cout << "Penyebut ke-" << i + 1 << " (>= 1): ";
            cin >> penyebut[i];
        } while (penyebut[i] < 1);
    }

    ll KPK;
    if (n == 2) KPK = kpk(penyebut[0],penyebut[1]);
    else KPK = kpk(kpk(penyebut[0],penyebut[1]),penyebut[2]);

    cout << "\nKPK = " << KPK << endl;
    return 0;
}