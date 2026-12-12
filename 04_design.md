# 04 - Design Aplikasi CLI

**Project:** Alat untuk memantau nilai mahasiswa, simulasi IP yang didapat oleh mahasiswa, dan prioritas tugas mahasiswa ITS.

**Bahasa & Platform:** C Language (Terminal / CLI).

**Penyimpanan:** Local File (`.txt`)  


## 1. Gambaran Umum & Struktur File

Program ini dibuat dalam satu file kode utama (`main.c`) agar mudah dijalankan dan di-compile di terminal. Selama program berjalan, data disimpan sementara di memori memakai array `struct`, dan setiap kali ada data yang ditambah, diubah, atau dihapus, program langsung menyimpannya ke file `.txt` secara otomatis supaya data tidak hilang saat program ditutup.

```text
project/
├── main.c       # seluruh kode program (menu, perhitungan, dan baca/tulis file)
├── matkul.txt   # menyimpan data mata kuliah, bobot, dan nilai
├── jadwal.txt   # menyimpan jadwal kuis, ets, dan eas
└── tugas.txt    # menyimpan daftar tugas beserta deadline dan statusnya
```

## 2. Struktur data (`struct`)

Program memakai tiga `struct` utama untuk menampung data:

* **`matakuliah`**: menyimpan `nama`, `sks`, nilai tiap komponen (`n_tugas`, `n_kuis`, `n_ets`, `n_eas`), persentase bobot masing-masing (`b_tugas`, `b_kuis`, `b_ets`, `b_eas`), dan `target_indeks`. jika ada nilai yang belum keluar, nilainya diisi `-1` agar tidak ikut dihitung dulu
* **`jadwal`**: menyimpan `nama` kegiatan, `jenis` (kuis, ets, atau eas), dan `tanggal` dengan format `yyyy-mm-dd`
* **`tugas`**: menyimpan `nama` tugas, `deadline` dengan format `yyyy-mm-dd`, dan status `selesai` (`0` jika belum selesai, `1` jika sudah selesai). format tanggal `yyyy-mm-dd` dipilih supaya daftar tugas bisa langsung diurutkan dari deadline terdekat memakai perbandingan teks biasa (`strcmp`)

## 3. Format Penyimpanan File (`.txt`)

Data di dalam file `.txt` dipisahkan menggunakan tanda pipa (`|`) agar tidak bentrok dengan spasi pada nama mata kuliah atau nama tugas.

* **`matkul.txt`**: `nama|sks|n_tugas|n_kuis|n_ets|n_eas|b_tugas|b_kuis|b_ets|b_eas|target_indeks`  
  contoh: `pemrograman lanjut|3|85.00|80.00|78.00|-1.00|20.00|20.00|30.00|30.00|3.50`
* **`jadwal.txt`**: `nama|jenis|tanggal`  
  contoh: `eas pemrograman lanjut|eas|2026-12-21`
* **`tugas.txt`**: `nama|deadline|selesai`  
  contoh: `laporan fp pmpl|2026-12-13|0`


## 4. aturan perhitungan & alur fitur

1. **Konversi Nilai ITS:**
   Nilai akhir tiap mata kuliah dihitung dari komponen yang nilainya sudah masuk, lalu diubah ke skala nilai ITS: 
   * **a** (86–100 = 4.0)
   * **ab** (76–85 = 3.5) 
   * **b** (66–75 = 3.0)
   * **bc** (61–65 = 2.5)
   * **c** (56–60 = 2.0)
   * **d** (41–55 = 1.0)
   * **e** (0–40 = 0.0)
2. **Perkiraan IP Semester:**
   IP Semester dihitung dari jumlah `(bobot indeks × sks)` dibagi total seluruh sks yang diambil oleh mahasiswa.
3. **Simulasi Target Nilai:**
   Program menghitung selisih antara target nilai mata kuliah dengan poin yang sudah terkumpul, lalu membaginya dengan sisa bobot yang nilainya masih `-1`. jika nilai minimal yang dibutuhkan lebih dari 100, program memberi tahu bahwa target tersebut sudah tidak mungkin tercapai.
4. **Prioritas Tugas:**
   Program otomatis mengurutkan daftar tugas aktif dari tanggal deadline paling dekat setiap kali menu tugas dibuka atau tugas baru ditambahkan.


## 5. Tampilan Menu Terminal (CLI)

Saat dijalankan, program menampilkan ringkasan ip saat ini dan tugas terdekat di bagian atas, diikuti pilihan menu utama:

```text
|| ITS Academic Progress & Task Tracker (CLI) ||

Prediksi IP Semester   : 3.64 (18 sks)
Tugas Terdekat         : laporan fp pmpl (2026-12-13)

1. Manajemen mata kuliah & komponen nilai
2. Kalkulasi ip & simulasi target nilai
3. Manajemen jadwal kegiatan penting
4. Manajemen & prioritas tugas
0. Keluar

Pilih menu [0-4]: 
```

## 6. Validasi Input

Agar program tidak crash atau error saat pengguna salah mengetik, setiap input angka dicek terlebih dahulu menggunakan fungsi validasi khusus. jika pengguna memasukkan huruf pada kolom angka, sisa input dibersihkan dari buffer dan program meminta pengguna mengetik ulang. Selain itu, saat menambah mata kuliah baru, program memastikan total bobot komponennya sudah tepat dan sesuai dengan sks yang diambil oleh user.
