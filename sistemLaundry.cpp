#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cctype>
#include <ctime>
using namespace std;

/*=====Konstanta=====*/
const char NAMA_FILE[] = "transaksi.dat";
const double TARIF_CUCI = 8000;
const double TARIF_SETRIKA = 10000;

/*=====Struktur Record=====*/
struct Transaksi {
    char noTransaksi[20];
    char tanggal[11];
    char namaPelanggan[50];
    float kgCuciSaja;
    float kgCuciSetrika;
    double totalBiaya;
    char status;
};

/*=====Input=====*/
bool bacaBaris(const char pesan[], char hasil[], int ukuran);
void pesanTidakValid();
void inputNomor(char no[]);

/*=====Validasi=====*/
bool validasiTanggal(const char tgl[]);
void inputTanggal(const char pesan[], char tgl[]);
float inputBerat(const char pesan[]);

/*=====Perhitungan dan Format=====*/
double hitungTotal(float kc, float ks);
int hitungLamaHari(float totalKg);
void hitungEstimasi(const char tgl[], int lama, char hasil[]);
void formatTanggal(const char asal[], char hasil[]);
const char* teksStatus(char status);
string formatRupiah(double nilai);

/*=====Operasi file=====*/
int hitungUrutan(const char tgl[]);
void buatNoTransaksi(const char tgl[], char no[]);
bool simpanTransaksi(const Transaksi &t);
int cariPosisi(const char no[], Transaksi &t);
bool updateRecord(int posisi, const Transaksi &t);

/*=====Tampilan=====*/
void cetakFaktur(const Transaksi &t);
void cetakLaporan(const char awal[], const char akhir[]);
void tampilMenu();

/*=====Menu=====*/
void penerimaanBaru();
void tampilSemua();
void cariTransaksi();
void ubahStatus();
void laporanHarian();
void laporanRentang();

/*=====Input=====*/
bool bacaBaris(const char pesan[], char hasil[], int ukuran) {
    string teks;
    while (true) {
        cout << pesan;
        if (!getline(cin, teks)) {
            cin.clear();
            return false;
        }
        if (teks.empty()) {
            pesanTidakValid();
        } else if (static_cast<int>(teks.length()) >= ukuran) {
            cout << "Input terlalu panjang. Maksimal " << ukuran - 1 << " karakter.\n";
        } else {
            strcpy(hasil, teks.c_str());
            return true;
        }
    }
}

void pesanTidakValid() {
    cout << "Data Transaksi tidak Valid!\n";
    cout << "Ulangi pengisian data.\n";
}

void inputNomor(char no[]) {
    bacaBaris("Masukkan nomor transaksi: ", no, 20);
}

/*=====Validasi=====*/
bool validasiTanggal(const char tgl[]) {
    if (strlen(tgl) != 10 || tgl[4] != '-' || tgl[7] != '-') return false;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit(static_cast<unsigned char>(tgl[i]))) return false;
    }

    int tahun = atoi(string(tgl, 4).c_str());
    int bulan = atoi(string(tgl + 5, 2).c_str());
    int hari = atoi(string(tgl + 8, 2).c_str());
    if (tahun < 1900 || bulan < 1 || bulan > 12) return false;

    const int hariDalamBulan[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int maksimum = hariDalamBulan[bulan - 1];
    bool kabisat = (tahun % 400 == 0) || (tahun % 4 == 0 && tahun % 100 != 0);
    if (bulan == 2 && kabisat) maksimum = 29;

    return hari >= 1 && hari <= maksimum;
}

void inputTanggal(const char pesan[], char tgl[]) {
    while (true) {
        if (!bacaBaris(pesan, tgl, 11)) return;
        if (validasiTanggal(tgl)) return;
        pesanTidakValid();
        cout << "Gunakan format YYYY-MM-DD, contoh 2026-12-18.\n";
    }
}

float inputBerat(const char pesan[]) {
    string baris;
    while (true) {
        cout << pesan;
        getline(cin, baris);
        stringstream ss(baris);
        float berat;
        char sisa;
        if ((ss >> berat) && !(ss >> sisa) && berat >= 0 && berat <= 1000) {
            return berat;
        }
        pesanTidakValid();
        cout << "Berat harus berupa angka dari 0 sampai 1000 kg.\n";
    }
}

/*=====Perhitungan dan Format=====*/
double hitungTotal(float kc, float ks) {
    return kc * TARIF_CUCI + ks * TARIF_SETRIKA;
}

int hitungLamaHari(float totalKg) {
    if (totalKg <= 2) return 1;
    if (totalKg <= 5) return 2;
    if (totalKg <= 10) return 3;
    return 4;
}

void hitungEstimasi(const char tgl[], int lama, char hasil[]) {
    int tahun = atoi(string(tgl, 4).c_str());
    int bulan = atoi(string(tgl + 5, 2).c_str());
    int hari = atoi(string(tgl + 8, 2).c_str());

    tm waktu = {};
    waktu.tm_year = tahun - 1900;
    waktu.tm_mon = bulan - 1;
    waktu.tm_mday = hari + lama;
    waktu.tm_hour = 12;
    waktu.tm_isdst = -1;
    mktime(&waktu);

    sprintf(hasil, "%04d-%02d-%02d",
            waktu.tm_year + 1900, waktu.tm_mon + 1, waktu.tm_mday);
}

void formatTanggal(const char asal[], char hasil[]) {
    if (strlen(asal) == 10)
        sprintf(hasil, "%.2s-%.2s-%.4s", asal + 8, asal + 5, asal);
    else
        strcpy(hasil, "-");
}

const char* teksStatus(char status) {
    if (status == 'P') return "PROSES";
    if (status == 'S') return "SELESAI";
    if (status == 'D') return "DIAMBIL";
    return "TIDAK DIKETAHUI";
}

string formatRupiah(double nilai) {
    long long angka = static_cast<long long>(nilai + 0.5);
    string teks = to_string(angka);
    int posisi = static_cast<int>(teks.length()) - 3;
    while (posisi > 0) {
        teks.insert(posisi, ".");
        posisi -= 3;
    }
    return "Rp" + teks;
}

/*=====Main=====*/
int main() {
    return 0;
}