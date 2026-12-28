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

/*=====Main=====*/
int main() {
    return 0;
}