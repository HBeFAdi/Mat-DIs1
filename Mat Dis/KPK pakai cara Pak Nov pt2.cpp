#include <iostream>
#include <vector>

#define pb push_back

using namespace std;

bool CekPrima(int n) {
    if (n <= 1) return false;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

long long KPK(vector<int> penyebut) {
    vector<int> FaktorPrima;
    long long kpk = 1;
    int faktorPrima = 2, banyak = (int)penyebut.size();

    while (true) {
        int bisaDibagi = 0;
        int maks = 0;

        for (int i = 0; i < banyak; i++) {
            if (penyebut[i] % faktorPrima == 0) bisaDibagi++;
            if (penyebut[i] > maks) maks = penyebut[i];
        }

        if (faktorPrima > maks) {
            for (int i = 0; i < banyak; i++) {
                if (penyebut[i] > 1) FaktorPrima.pb(penyebut[i]);
            } 
            break;
        }
        if (bisaDibagi >= 1) {
            for (int i = 0; i < banyak; i++) {
                if (penyebut[i] % faktorPrima == 0) penyebut[i] /= faktorPrima;
            }
            if (faktorPrima > 1) FaktorPrima.pb(faktorPrima);
        } else {
            do {
                faktorPrima++;
            } while (!CekPrima(faktorPrima));
        }
    }

    cout << "\nSemua Faktor Prima = ";
    for (int i = 0; i < (int)FaktorPrima.size(); i++){
        cout << FaktorPrima[i] << " ";
        kpk *= FaktorPrima[i];
    }
    return kpk;
}

int main() {
    int n;
    cout << "Masukkan jumlah bilangan: ";
    cin >> n;

    vector<int> penyebut(n);
    for (int i = 0; i < n; i++) {
        cout << "Penyebut ke-" << i + 1 << ": ";
        cin >> penyebut[i];
    }

    int kpk = KPK(penyebut);
    cout << "\nKPK = " << kpk;
    return 0;
}