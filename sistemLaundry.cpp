/*
| Farrel Aditya Hermawan | 261511044 |
| Muhammad Azriel Febriansyah | 261511058 |
*/

#include <iostream>
#include <fstream>
#include <sstream>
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
        if (!getline(cin, teks)) exit(0);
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
    no[0] = toupper(static_cast<unsigned char>(no[0]));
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
        bacaBaris(pesan, tgl, 11);
        if (validasiTanggal(tgl)) return;
        pesanTidakValid();
        cout << "Gunakan format YYYY-MM-DD, contoh 2026-12-18.\n";
    }
}

float inputBerat(const char pesan[]) {
    string baris;
    while (true) {
        cout << pesan;
        if (!getline(cin, baris)) exit(0);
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
    if (status == 'P') return "Proses";
    if (status == 'S') return "Selesai";
    return "Diambil";
}

string formatRupiah(double nilai) {
    string angka = to_string((long long)(nilai + 0.5));
    for (int i = (int)angka.length() - 3; i > 0; i -= 3)
        angka.insert(i, ".");
    return "Rp" + angka;
}

/*=====Operasi file=====*/
int hitungUrutan(const char tgl[]) {
    ifstream file(NAMA_FILE, ios::binary);
    Transaksi t;
    int jumlah = 0;
    while (file.read((char*)&t, sizeof(t)))
        if (strcmp(t.tanggal, tgl) == 0) jumlah++;
    return jumlah + 1;
}

void buatNoTransaksi(const char tgl[], char no[]) {
    snprintf(no, 20, "L%03d%.4s%.2s%.2s",
             hitungUrutan(tgl), tgl, tgl + 5, tgl + 8);
}

bool simpanTransaksi(const Transaksi &t) {
    ofstream file(NAMA_FILE, ios::binary | ios::app);
    if (!file) return false;
    file.write((const char*)&t, sizeof(t));
    return file.good();
}

// Mengembalikan indeks record, atau -1 jika tidak ada
int cariPosisi(const char no[], Transaksi &t) {
    ifstream file(NAMA_FILE, ios::binary);
    int i = 0;
    while (file.read((char*)&t, sizeof(t))) {
        if (strcmp(t.noTransaksi, no) == 0) return i;
        i++;
    }
    return -1;
}

bool updateRecord(int posisi, const Transaksi &t) {
    fstream file(NAMA_FILE, ios::in | ios::out | ios::binary);
    if (!file) return false;
    file.seekp(posisi * sizeof(t));
    file.write((const char*)&t, sizeof(t));
    return file.good();
}

/*=====Tampilan=====*/
void cetakFaktur(const Transaksi &t) {
    char terima[11], isoSelesai[11], estimasi[11];
    float totalKg = t.kgCuciSaja + t.kgCuciSetrika;
    formatTanggal(t.tanggal, terima);
    hitungEstimasi(t.tanggal, hitungLamaHari(totalKg), isoSelesai);
    formatTanggal(isoSelesai, estimasi);

    cout << "\n==================================================\n"
         << "               Laundry Bersih Jaya\n"
         << "         Jl. Melati No. 12, Jakarta\n"
         << "               Telp. 021-1234567\n"
         << "           FAKTUR PENERIMAAN LAUNDRY\n"
         << "==================================================\n"
         << "No. Transaksi    : " << t.noTransaksi << '\n'
         << "Tanggal Terima   : " << terima << '\n'
         << "Nama Pelanggan   : " << t.namaPelanggan << '\n'
         << "--------------------------------------------------\n"
         << "Cuci Saja        : " << t.kgCuciSaja << " kg = "
         << formatRupiah(t.kgCuciSaja * TARIF_CUCI) << '\n'
         << "Cuci + Setrika   : " << t.kgCuciSetrika << " kg = "
         << formatRupiah(t.kgCuciSetrika * TARIF_SETRIKA) << '\n'
         << "--------------------------------------------------\n"
         << "Total Berat      : " << totalKg << " kg\n"
         << "Total Biaya      : " << formatRupiah(t.totalBiaya) << '\n'
         << "Status           : " << teksStatus(t.status) << '\n'
         << "Estimasi Selesai : " << estimasi << '\n'
         << "==================================================\n";
}

void tampilMenu() {
    cout << "\n=== Sistem Laundry ===\n"
         << "1. Penerimaan Cucian Baru\n"
         << "2. Tampilkan Semua Transaksi\n"
         << "3. Cari Transaksi\n"
         << "4. Ubah Status Pengerjaan\n"
         << "5. Laporan Harian\n"
         << "6. Laporan Rentang Tanggal\n"
         << "0. Keluar\n";
}

/*=====Menu=====*/
void penerimaanBaru() {
    Transaksi t = {};
    inputTanggal("Tanggal Terima (YYYY-MM-DD) : ", t.tanggal);

    while (true) {
        bool muat = bacaBaris("Nama Pelanggan              : ", t.namaPelanggan, 50);
        if (muat && strspn(t.namaPelanggan, " \t") < strlen(t.namaPelanggan)) break;
        pesanTidakValid();
    }

    while (true) {
        t.kgCuciSaja = inputBerat("Berat Cuci Saja (kg)        : ");
        t.kgCuciSetrika = inputBerat("Berat Cuci + Setrika (kg)   : ");
        if (t.kgCuciSaja + t.kgCuciSetrika > 0) break;
        pesanTidakValid();
    }

    t.totalBiaya = hitungTotal(t.kgCuciSaja, t.kgCuciSetrika);
    t.status = 'P';
    buatNoTransaksi(t.tanggal, t.noTransaksi);

    if (simpanTransaksi(t)) cetakFaktur(t);
    else cout << "Gagal menyimpan data.\n";
}

void cetakLaporan(const char awal[], const char akhir[]) {
    ifstream file(NAMA_FILE, ios::binary);
    Transaksi t;
    float totalCuci = 0, totalSetrika = 0;
    double totalBiaya = 0;
    char a[11], b[11];
    formatTanggal(awal, a);
    formatTanggal(akhir, b);

    cout << "\nLAPORAN TRANSAKSI LAUNDRY\nPeriode: " << a << " s.d. " << b << "\n\n";
    cout << left << setw(15) << "No. Transaksi" << setw(22) << "Pelanggan"
         << right << setw(7) << "Cuci" << setw(9) << "Setrika"
         << setw(7) << "Total" << setw(14) << "Biaya" << '\n'
         << string(74, '-') << '\n';

    while (file.read((char*)&t, sizeof(t))) {
        if (strcmp(t.tanggal, awal) >= 0 && strcmp(t.tanggal, akhir) <= 0) {
            cout << left << setw(15) << t.noTransaksi
                 << setw(22) << string(t.namaPelanggan).substr(0, 21)
                 << right << setw(7) << t.kgCuciSaja << setw(9) << t.kgCuciSetrika
                 << setw(7) << t.kgCuciSaja + t.kgCuciSetrika
                 << setw(14) << formatRupiah(t.totalBiaya) << '\n';
            totalCuci += t.kgCuciSaja;
            totalSetrika += t.kgCuciSetrika;
            totalBiaya += t.totalBiaya;
        }
    }

    cout << string(74, '-') << '\n'
         << left << setw(37) << "TOTAL"
         << right << setw(7) << totalCuci << setw(9) << totalSetrika
         << setw(7) << totalCuci + totalSetrika
         << setw(14) << formatRupiah(totalBiaya) << '\n';
}

void tampilSemua() {
    ifstream file(NAMA_FILE, ios::binary);
    Transaksi t;
    int jumlah = 0;
    while (file.read((char*)&t, sizeof(t))) {
        cetakFaktur(t);
        jumlah++;
    }
    if (jumlah == 0) cout << "Belum ada data transaksi.\n";
}

void cariTransaksi() {
    char no[20];
    Transaksi t;
    inputNomor(no);
    if (cariPosisi(no, t) != -1) cetakFaktur(t);
    else cout << "Data tidak ditemukan.\n";
}

void ubahStatus() {
    char no[20], jawab[10];
    Transaksi t;
    inputNomor(no);
    int posisi = cariPosisi(no, t);

    if (posisi == -1) {
        cout << "Data tidak ditemukan.\n";
        return;
    }
    if (t.status == 'D') {
        cout << "Cucian sudah diambil.\n";
        return;
    }

    char baru = (t.status == 'P') ? 'S' : 'D';
    cout << "Status " << teksStatus(t.status) << " -> " << teksStatus(baru) << '\n';
    bacaBaris("Ubah status? (y/n) : ", jawab, 10);

    if (tolower((unsigned char)jawab[0]) == 'y') {
        t.status = baru;
        if (updateRecord(posisi, t)) cout << "Status berhasil diubah.\n";
        else cout << "Gagal mengubah status.\n";
    } else {
        cout << "Status tidak diubah.\n";
    }
}

void laporanHarian() {
    char tgl[11];
    inputTanggal("Tanggal (YYYY-MM-DD) : ", tgl);
    cetakLaporan(tgl, tgl);
}

void laporanRentang() {
    char awal[11], akhir[11];
    while (true) {
        inputTanggal("Tanggal awal  (YYYY-MM-DD) : ", awal);
        inputTanggal("Tanggal akhir (YYYY-MM-DD) : ", akhir);
        if (strcmp(awal, akhir) <= 0) break;
        pesanTidakValid();
    }
    cetakLaporan(awal, akhir);
}

/*=====Main=====*/
int main() {
    string baris;
    char pilih;
    do {
        tampilMenu();
        cout << "Pilih menu: ";
        if (!getline(cin, baris)) break;
        pilih = (baris.length() == 1) ? baris[0] : 'x';

        switch (pilih) {
            case '1': penerimaanBaru(); break;
            case '2': tampilSemua();    break;
            case '3': cariTransaksi();  break;
            case '4': ubahStatus();     break;
            case '5': laporanHarian();  break;
            case '6': laporanRentang(); break;
            case '0': cout << "Program selesai.\n"; break;
            default:
                cout << "Nilai opsi menu tidak valid, masukkan nilai 0 sampai 6.\n";
        }
    } while (pilih != '0');
    return 0;
}
