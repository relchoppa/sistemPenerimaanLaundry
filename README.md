# sistemPenerimaanLaundry

**Aplikasi Sistem Penerimaan Laundry** (*Laundry Receiving System*)

Tugas Besar Dasar Pemrograman. Program ini membantu petugas laundry mencatat transaksi penerimaan cucian, menghitung total berat dan biaya berdasarkan jenis layanan, menentukan estimasi selesai, serta memantau status pengerjaan dan pengambilan cucian.

## Anggota

| Nama | NIM |
|---|---|
| Farrel Aditya Hermawan | 261511044 |
| Muhammad Azriel Febriansyah | 261511058 |

## Fitur

- Mencatat transaksi penerimaan cucian.
- Membuat nomor transaksi secara otomatis berdasarkan tanggal.
- Memvalidasi tanggal, nama pelanggan, dan berat cucian.
- Menghitung total berat dan biaya layanan.
- Menentukan estimasi tanggal selesai.
- Menyimpan data transaksi menggunakan file biner.
- Menampilkan seluruh data transaksi.
- Mencari transaksi berdasarkan nomor transaksi.
- Mengubah status pengerjaan dan pengambilan cucian.
- Mencetak faktur penerimaan laundry.
- Menampilkan laporan transaksi harian.
- Menampilkan laporan transaksi berdasarkan rentang tanggal.
- Menghitung rekapitulasi berat dan biaya transaksi.

## Jenis Layanan

| Kode | Jenis Layanan | Tarif per kg |
|---|---|---|
| 1 | Cuci Saja | Rp8.000 |
| 2 | Cuci + Setrika | Rp10.000 |

## Alur Program

1. Tampilkan menu utama.
2. Baca pilihan menu dari pengguna.
3. Jalankan proses sesuai pilihan menu.

| Pilihan | Fungsi |
|---|---|
| 1 | Mencatat transaksi baru, menghitung biaya, menyimpan data, dan mencetak faktur |
| 2 | Menampilkan seluruh transaksi |
| 3 | Mencari transaksi berdasarkan nomor transaksi |
| 4 | Mengubah status pengerjaan |
| 5 | Menampilkan laporan transaksi harian |
| 6 | Menampilkan laporan transaksi berdasarkan rentang tanggal |
| 0 | Keluar dari program |

Pilihan lain menampilkan pesan kesalahan dan meminta masukan ulang.

## Modul

| Modul | Tugas |
|---|---|
| `tampilMenu()` | Menampilkan menu utama |
| `validasiTanggal()` | Memeriksa validitas tanggal |
| `inputTanggal()` | Membaca dan memvalidasi tanggal |
| `inputBerat()` | Membaca dan memvalidasi berat cucian |
| `hitungTotal()` | Menghitung total biaya transaksi |
| `hitungLamaHari()` | Menentukan lama pengerjaan berdasarkan total berat |
| `hitungEstimasi()` | Menghitung tanggal estimasi selesai |
| `formatTanggal()` | Mengubah format tanggal menjadi DD-MM-YYYY |
| `teksStatus()` | Mengubah kode status menjadi keterangan |
| `hitungUrutan()` | Menentukan nomor urut transaksi per tanggal |
| `buatNoTransaksi()` | Membuat nomor transaksi otomatis |
| `simpanTransaksi()` | Menyimpan record transaksi ke file biner |
| `cariPosisi()` | Mencari posisi record berdasarkan nomor transaksi |
| `updateRecord()` | Memperbarui record transaksi |
| `penerimaanBaru()` | Memproses penerimaan cucian baru |
| `tampilSemua()` | Menampilkan seluruh data transaksi |
| `cariTransaksi()` | Memproses pencarian transaksi |
| `ubahStatus()` | Mengubah status pengerjaan transaksi |
| `laporanHarian()` | Membuat laporan transaksi harian |
| `laporanRentang()` | Membuat laporan berdasarkan rentang tanggal |
| `cetakFaktur()` | Mencetak faktur penerimaan laundry |
| `cetakLaporan()` | Mencetak tabel laporan transaksi |
| `bacaBaris()` | Membaca satu baris masukan dan mendeteksi input yang terlalu panjang |
| `pesanTidakValid()` | Menampilkan pesan data tidak valid |
| `formatRupiah()` | Mengubah nilai biaya menjadi format Rupiah |
| `inputNomor()` | Membaca nomor transaksi yang akan dicari atau diubah |

## Data Masukan dan Validasi

| Data | Syarat |
|---|---|
| Tanggal terima | Format YYYY-MM-DD dan tanggal harus valid |
| Nama pelanggan | Tidak boleh kosong dan boleh mengandung spasi |
| Berat Cuci Saja | Angka ≥ 0 |
| Berat Cuci + Setrika | Angka ≥ 0 |
| Total berat | Salah satu jenis layanan harus memiliki berat > 0 |
| Pilihan menu | 0 sampai 6 |
| Nomor transaksi | Harus sesuai dengan transaksi yang tersimpan |
| Nomor transaksi | Harus sesuai dengan transaksi yang tersimpan |
| Berat per layanan | Maksimal 1000 kg |
| Nama pelanggan | Maksimal 49 karakter |
| Tahun | Minimal 1900 |
| Rentang tanggal | Tanggal awal ≤ tanggal akhir |

Jika data transaksi tidak valid, program menampilkan pesan berikut dan meminta data diisi ulang:

```text
Data Transaksi tidak Valid!
Ulangi pengisian data.
```

## Perhitungan

```text
Total Berat  = Berat Cuci Saja + Berat Cuci + Setrika

Total Biaya  = (Berat Cuci Saja × 8.000)
             + (Berat Cuci + Setrika × 10.000)
```

Estimasi waktu pengerjaan berdasarkan total berat:

| Total Berat | Lama Pengerjaan |
|---|---|
| ≤ 2 kg | 1 hari |
| > 2 – 5 kg | 2 hari |
| > 5 – 10 kg | 3 hari |
| > 10 kg | 4 hari |

Status pengerjaan:

| Kode | Status | Keterangan |
|---|---|---|
| P | Proses | Cucian sedang dikerjakan |
| S | Selesai | Cucian selesai dikerjakan |
| D | Diambil | Cucian telah diambil pelanggan |

Perubahan status hanya dapat dilakukan secara berurutan:

```text
PROSES → SELESAI → DIAMBIL
```

Sebelum status diubah, program meminta konfirmasi (y/n).

## Format Nomor Transaksi

Nomor transaksi dibuat secara otomatis menggunakan format:

```text
L + Nomor Urut (3 digit) + Tanggal (YYYYMMDD)
```

Contoh:

| Nomor Transaksi | Keterangan |
|---|---|
| L00120261218 | Transaksi pertama tanggal 18-12-2026 |
| L00220261218 | Transaksi kedua tanggal 18-12-2026 |
| L00320261218 | Transaksi ketiga tanggal 18-12-2026 |

Nomor urut dimulai kembali dari 001 untuk setiap tanggal yang berbeda.

## Penyimpanan Data

Seluruh data transaksi disimpan menggunakan file biner:

```text
transaksi.dat
```

File dibuat secara otomatis ketika transaksi pertama berhasil disimpan. Data dapat dibaca kembali ketika program dijalankan, sehingga transaksi tidak hilang setelah program ditutup.
