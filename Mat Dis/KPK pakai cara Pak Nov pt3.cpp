#include <iostream>
#include <vector>

#define pb push_back

using namespace std;

bool CekPrima(int n) {
    if (n <= 1) return false;
    for (long long i = 2; i * i <= n; i++) {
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

        if (maks <= 1) break;

        if (bisaDibagi >= 1) {
            for (int i = 0; i < banyak; i++) {
                if (penyebut[i] % faktorPrima == 0) penyebut[i] /= faktorPrima;
            }
            FaktorPrima.pb(faktorPrima);
        } else {
            do {
                faktorPrima++;
            } while (!CekPrima(faktorPrima));
        }
    }

    cout << "\nSemua Faktor Prima = ";
    if (FaktorPrima.empty()) {
        cout << "1";
    } else {
        for (int i = 0; i < (int)FaktorPrima.size(); i++) {
            cout << FaktorPrima[i] << " ";
            kpk *= FaktorPrima[i];
        }
    }
    return kpk;
}

int main() {
    int n;
    do {
        cout << "Masukkan jumlah bilangan: "; cin >> n;
    } while (n < 2 || n > 3);
    
    vector<int> penyebut(n);
    for (int i = 0; i < n; i++) {
        do {
            cout << "Penyebut ke-" << i + 1 << " (>= 1): ";
            cin >> penyebut[i];
        } while (penyebut[i] < 1);
    }

    long long kpk = KPK(penyebut);
    cout << "\nKPK = " << kpk << endl;
    return 0;
}