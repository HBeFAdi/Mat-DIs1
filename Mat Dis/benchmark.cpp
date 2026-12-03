#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <string>

using namespace std;
using ll = long long;
#define pb push_back

// ==================== METODE 1: ALGORITMA EUKLIDES ====================
ll fpb(ll a, ll b) {
    while (b != 0) {
        ll sisa = a % b;
        a = b;
        b = sisa;
    }
    return a;
}

ll kpkEuklides(ll a, ll b) {
    ll hasil = a / fpb(a, b) * b;
    if (hasil > 2147483648LL) return 2147483648LL;
    else return hasil;
}

ll kpkEuklidesVec(const vector<int>& penyebut) {
    ll hasil = 1;
    for (int x : penyebut) {
        hasil = kpkEuklides(hasil, x);
    }
    return hasil;
}

// ==================== METODE 2: FAKTORISASI PRIMA ====================
bool CekPrima(int n) {
    if (n <= 1) return false;
    for (long long i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

ll KPK_FaktorPrima(vector<int> penyebut) {
    vector<int> FaktorPrima;
    ll kpk = 1;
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

    // Output cout dinonaktifkan selama benchmark agar tidak memengaruhi waktu ukur
    for (int i = 0; i < (int)FaktorPrima.size(); i++) {
        kpk *= FaktorPrima[i];
    }
    return kpk;
}

// Wrapper sesuai program utama (dengan optimasi 2 bilangan prima berbeda)
ll kpkFaktorDenganOptimasi(const vector<int>& penyebut) {
    if (penyebut.size() == 1) return penyebut[0];
    if (penyebut.size() == 2 && penyebut[0] != penyebut[1] &&
        CekPrima(penyebut[0]) && CekPrima(penyebut[1])) {
        return (ll)penyebut[0] * penyebut[1];
    }
    return KPK_FaktorPrima(penyebut);
}

// ==================== FUNGSI BENCHMARK ====================
struct TestCase {
    string nama;
    vector<int> data;
    int iterasiFaktor; // Jumlah pengulangan untuk metode faktor prima
};

// Variabel volatile mencegah kompiler menghapus loop saat optimasi (-O2)
volatile ll sink = 0;

void jalankanBenchmarkKasus(const TestCase& tc) {
    int iterEuklides = max(tc.iterasiFaktor, 10000);

    // 1. Ukur Algoritma Euklides
    auto t1 = chrono::steady_clock::now();
    ll hasilEuklides = 0;
    for (int i = 0; i < iterEuklides; i++) {
        hasilEuklides = kpkEuklidesVec(tc.data);
        sink = hasilEuklides;
    }
    auto t2 = chrono::steady_clock::now();
    double rataEuklidesUs =
        chrono::duration<double, micro>(t2 - t1).count() / iterEuklides;

    // 2. Ukur Metode Faktorisasi Prima (dengan optimasi program utama)
    auto t3 = chrono::steady_clock::now();
    ll hasilFaktor = 0;
    for (int i = 0; i < tc.iterasiFaktor; i++) {
        hasilFaktor = kpkFaktorDenganOptimasi(tc.data);
        sink = hasilFaktor;
    }
    auto t4 = chrono::steady_clock::now();
    double rataFaktorUs =
        chrono::duration<double, micro>(t4 - t3).count() / tc.iterasiFaktor;

    double rasio = (rataEuklidesUs > 0) ? (rataFaktorUs / rataEuklidesUs) : 0;

    cout << left << setw(38) << tc.nama
         << right << setw(14) << hasilEuklides
         << setw(14) << fixed << setprecision(3) << rataEuklidesUs
         << setw(16) << fixed << setprecision(3) << rataFaktorUs
         << setw(12) << fixed << setprecision(1) << rasio << "x\n";
}

// ==================== BENCHMARK PRINSIP INKLUSI-EKSKLUSI ====================
void benchmarkPIE() {
    // 10 bilangan pembagi -> 2^10 - 1 = 1023 himpunan bagian tak kosong
    vector<int> pembagi = {6, 10, 14, 15, 21, 22, 26, 34, 38, 2018};
    ll N = 1000000000LL; // Batas rentang [1..1.000.000.000]
    int m = (int)pembagi.size();

    // 1. PIE dengan Algoritma Euklides
    auto t1 = chrono::steady_clock::now();
    ll totalEuklides = 0;
    for (int mask = 1; mask < (1 << m); mask++) {
        ll curKpk = 1;
        int bitCount = 0;
        for (int i = 0; i < m; i++) {
            if (mask & (1 << i)) {
                curKpk = kpkEuklides(curKpk, pembagi[i]);
                bitCount++;
            }
        }
        if (bitCount % 2 == 1) totalEuklides += N / curKpk;
        else totalEuklides -= N / curKpk;
    }
    auto t2 = chrono::steady_clock::now();
    double waktuEuklidesMs = chrono::duration<double, milli>(t2 - t1).count();

    // 2. PIE dengan Faktorisasi Prima (termasuk optimasi 2 prima)
    auto t3 = chrono::steady_clock::now();
    ll totalFaktor = 0;
    for (int mask = 1; mask < (1 << m); mask++) {
        vector<int> subset;
        for (int i = 0; i < m; i++) {
            if (mask & (1 << i)) subset.pb(pembagi[i]);
        }
        ll curKpk = kpkFaktorDenganOptimasi(subset);
        if (subset.size() % 2 == 1) totalFaktor += N / curKpk;
        else totalFaktor -= N / curKpk;
    }
    auto t4 = chrono::steady_clock::now();
    double waktuFaktorMs = chrono::duration<double, milli>(t4 - t3).count();

    cout << "\n=== BENCHMARK PRINSIP INKLUSI-EKSKLUSI (n = 10, 1023 subset, N = 10^9) ===\n";
    cout << "Pembagi: {6, 10, 14, 15, 21, 22, 26, 34, 38, 2018}\n";
    cout << "Hasil PIE (Euklides)      : " << totalEuklides
         << " | Waktu: " << fixed << setprecision(3) << waktuEuklidesMs << " ms\n";
    cout << "Hasil PIE (Faktor Prima)  : " << totalFaktor
         << " | Waktu: " << fixed << setprecision(3) << waktuFaktorMs << " ms\n";
    if (waktuEuklidesMs > 0) {
        cout << "Rasio Kecepatan           : Euklides "
             << fixed << setprecision(1) << (waktuFaktorMs / waktuEuklidesMs)
             << "x lebih cepat\n";
    }
}

int main() {
    vector<TestCase> kasusUji = {
        {"1. Kecil {12, 18, 24}",                {12, 18, 24},        5000},
        {"2. Sedang {120, 180, 210, 350}",       {120, 180, 210, 350}, 2000},
        {"3. 2 Prima {1009, 1013} (shortcut)",   {1009, 1013},        5000},
        {"4. Komposit {2018, 2026}",             {2018, 2026},        200},
        {"5. Komposit {20014, 20018}",           {20014, 20018},      20},
        {"6. Komposit besar {199982, 6}",        {199982, 6},         5}
    };

    cout << "=== BENCHMARK PERHITUNGAN KPK (RATA-RATA PER PANGGILAN DALAM MIKRODETIK) ===\n";
    cout << left << setw(38) << "Kasus Uji"
         << right << setw(14) << "Hasil KPK"
         << setw(14) << "Euklides(us)"
         << setw(16) << "FaktorPrm(us)"
         << setw(13) << "Rasio\n";
    cout << string(95, '-') << "\n";

    for (const auto& tc : kasusUji) {
        jalankanBenchmarkKasus(tc);
    }

    benchmarkPIE();
    return 0;
}