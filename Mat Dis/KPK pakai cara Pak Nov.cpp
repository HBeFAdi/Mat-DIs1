#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cout << "Masukkan jumlah bilangan: ";
    cin >> n;

    vector<int> angka(n);
    for (int i = 0; i < n; i++) {
        cout << "Bilangan ke-" << i + 1 << ": ";
        cin >> angka[i];
    }

    long long kpk = 1;
    int pembagi = 2;

    while (true) {
        int bisaDibagi = 0;
        int maks = 0;

        // Hitung berapa angka yang habis dibagi oleh pembagi
        for (int i = 0; i < n; i++) {
            if (angka[i] % pembagi == 0) bisaDibagi++;
            if (angka[i] > maks) maks = angka[i];
        }

        // Berhenti jika pembagi sudah melebihi angka terbesar yang tersisa
        if (pembagi > maks) break;

        if (bisaDibagi >= 2) {
            // Bagi semua angka yang habis dibagi, lalu kalikan ke kpk
            for (int i = 0; i < n; i++) {
                if (angka[i] % pembagi == 0) angka[i] /= pembagi;
            }
            kpk *= pembagi;
        } else {
            // Lanjut ke pembagi berikutnya
            pembagi++;
        }
    }

    // Kalikan kpk dengan semua sisa angka di baris terakhir
    for (int i = 0; i < n; i++) {
        kpk *= angka[i];
    }

    cout << "KPK = " << kpk << endl;
    return 0;
}