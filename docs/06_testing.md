# Laporan Pengujian Perangkat Lunak (V-Model)
**Aplikasi:** ITS Academic Progress & Task Tracker (`itsmanagement.c`)  
**Metodologi:** SDLC V-Model  

---

## 1. Pemetaan V-Model & Lingkungan Pengujian

Pengujian dilakukan secara berurutan dari tingkat unit hingga penerimaan pengguna untuk memvalidasi:

| Tahap Perancangan (Verifikasi) | Tahap Pengujian (Validasi) | Kode Uji | Fokus Verifikasi & Validasi |
| :--- | :--- | :--- | :--- |
| **Detailed Design** | **Unit Testing** | `UT-01` – `UT-06` | Validasi fungsi, rumus IPS ITS, batas konversi nilai, dan algoritma |
| **Architecture** | **Integration Testing** | `IT-01` – `IT-04` | Integrasi memori ke file `.txt` (`\|`), relasi kode matkul, dan cascading delete |
| **Requirements** | **System Testing** | `ST-01` – `ST-07` | Validasi menyeluruh 5 Functional Requirements & 2 Non-Functional Requirements |
| **User Needs** | **Acceptance Testing (UAT)** | `UAT-01` – `UAT-03` | Simulasi pemakaian nyata mahasiswa ITS selama satu semester berjalan |

### Lingkungan Pengujian
* **Bahasa & Compiler:** C (`GCC` dengan flag `-Wall -Wextra -lm`)
* **Sistem Operasi:** Windows Terminal (CLI)
* **Perintah Eksekusi Unit Test:**
  ```bash
  gcc tests/test_unit.c -o test_unit -lm && ./test_unit
  ```
* **Perintah Eksekusi System Test Otomatis:**
  ```bash
  gcc itsmanagement.c -o itsmanagement && ./itsmanagement < tests/skenario_input.txt
  ```

---

## 2. Unit Testing (Detailed Design)

Pengujian dilakukan secara terisolasi menggunakan pustaka standar `<assert.h>` pada `tests/test_unit.c`.

| ID Uji | Fungsi | Skenario & Input Uji | Hasil yang Diharapkan | Hasil Aktual | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **UT-01** | `tanggal_valid()` | Input `"2024-02-29"` (kabisat), `"2026-02-29"` (non kabisat), `"2026-13-01"`, dan `"15-12-2026"` | Mengembalikan `1` hanya untuk `"2024-02-29"` dan `0` untuk sisanya | Sesuai harapan (`assert` lolos) | PASS |
| **UT-02** | `tingkat()` | Uji nilai batas ITS: `40.0`, `40.5`, `85.0`, dan `85.5` | `40.0` $\rightarrow$ indeks `0` (E), `40.5` $\rightarrow$ `1` (D), `85.0` $\rightarrow$ `5` (AB), `85.5` $\rightarrow$ `6` (A) | Sesuai harapan (`assert` lolos) | PASS |
| **UT-03** | `hitung_ips()` | Matkul 1 (3 SKS): Tugas `90` (20%), Kuis `80` (10%), ETS `-1` (30%), EAS `-1` (40%); Matkul 2 (2 SKS): rata-rata `70` (B) | Komponen `-1` diabaikan; Matkul 1 mendapat `86.67` (A/4.0), IPS akhir = `3.60` | `3.60` (`assert` lolos) | PASS |
| **UT-04** | `hitung_ips()` & `sks_dinilai()` | Seluruh mata kuliah memiliki nilai komponen `-1` (belum ada nilai keluar) | `sks_dinilai()` mengembalikan `0` dan `hitung_ips()` mengembalikan `0` tanpa pembagian nol | `0` (`assert` lolos) | PASS |
| **UT-05** | `urutkan_tugas()` | Tugas A (`selesai = 1`, deadline `2026-12-01`) dan Tugas B (`selesai = 0`, deadline `2026-12-20`) | Tugas B (`selesai = 0`) ditempatkan di indeks `0` di atas tugas yang sudah selesai | Urutan sesuai (`assert` lolos) | PASS |
| **UT-06** | `urutkan_jadwal()` & `cari_matkul()` | Mengurutkan 3 tanggal acak dan mencari kode matkul terdaftar dan tidak terdaftar | Jadwal urut kronologis; `cari_matkul()` mengembalikan indeks valid atau `-1` | Sesuai harapan (`assert` lolos) | PASS |

---

## 3. Integration Testing (Architecture)

Pengujian memverifikasi komunikasi antara modul antarmuka CLI, array struktur data di memori, dan lapisan penyimpanan berkas (`data_matkul.txt`, `data_tugas.txt`, `data_jadwal.txt`).

| ID Uji | Komponen Terintegrasi | Skenario Uji | Hasil yang Diharapkan | Hasil Aktual | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **IT-01** | `simpan_*()` $\leftrightarrow$ `muat_data()` | Input 2 matkul, 2 jadwal (1 dengan catatan kosong), dan 2 tugas; keluar (`0`), lalu jalankan ulang program | Seluruh data dipulihkan dari ketiga file `.txt` tanpa terpotong atau bergeser kolom | Data termuat 100% utuh | PASS |
| **IT-02** | `pilih_matkul()` $\leftrightarrow$ `tambah_tugas()` / `tambah_jadwal()` | Mencoba menambah tugas/jadwal dengan kode matkul yang tidak terdaftar | Sistem menolak kode tidak dikenal sebelum menulis data ke array maupun file | Ditolak dengan pesan error | PASS |
| **IT-03** | `hapus_matkul()` $\leftrightarrow$ `tugas` & `jadwal` | Menghapus mata kuliah yang memiliki 2 tugas dan 1 jadwal terkait, lalu konfirmasi `1` | Matkul beserta seluruh tugas dan jadwal berkode sama terhapus dari memori dan file `.txt` | Data terhapus berantai | PASS |
| **IT-04** | `ubah_nilai()` / `proses_tugas()` $\leftrightarrow$ `tampil_menu()` | Mengubah nilai komponen matkul dan menandai tugas terdekat sebagai selesai (`1`) | Ringkasan `Prediksi IP Semester` dan `Tugas Terdekat` di menu utama langsung terbarui | Dashboard utama terbarui | PASS |

---

## 4. System Testing (Requirements)

Pengujian menyeluruh terhadap pemenuhan **5 Functional Requirements (FR-01 s.d. FR-05)** dan **2 Non-Functional Requirements (NFR-01 s.d. NFR-02)**, termasuk pengujian batas (*boundary*) dan input tidak valid (*negative test*).

| ID Uji | Requirement Terkait | Skenario & Input Uji | Hasil yang Diharapkan | Hasil Aktual | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **ST-01** | **FR-01** (Manajemen Matkul & Nilai) | Menambah matkul baru lewat Menu `1` dengan total bobot tidak `100%` (ditolak) lalu bobot valid `100%`, melihat daftar matkul, dan mengubah nilai komponen | Matkul tersimpan dengan validasi total bobot tepat `100%` serta rincian nilai tampil sesuai pembaruan | Sesuai harapan | PASS |
| **ST-02** | **FR-02** (Kalkulasi Perkiraan IPS) | Membuka menu `2` saat terdapat matkul dengan komponen lengkap maupun komponen bernilai `-1` (belum keluar) | Sistem menghitung nilai akhir berdasarkan bobot terisi, mengonversi ke huruf mutu ITS, dan menampilkan IPS tertimbang SKS | Sesuai harapan | PASS |
| **ST-03** | **FR-03** (Simulasi Target IPS) | Membuka Menu `3` dengan input target IPS realistis (`3.75`) serta target mustahil (`4.00` saat nilai awal rendah) | Menampilkan selisih IPS dan nilai minimal komponen tersisa, atau pesan `tidak mungkin tercapai` jika kebutuhan `> 100` | Sesuai harapan | PASS |
| **ST-04** | **FR-04** (Manajemen Jadwal Penting) | Menambah jadwal `kuis`, `ets`, dan `eas` dengan tanggal acak lewat Menu `4`, menampilkan daftar jadwal, lalu menghapus 1 jadwal | Jadwal tampil terurut kronologis (`yyyy-mm-dd`) dan data terhapus bersih berdasarkan ID | Sesuai harapan | PASS |
| **ST-05** | **FR-05** (Manajemen & Prioritas Tugas) | Menambah beberapa tugas lewat Menu `5` dengan *deadline acak, lalu menandai 1 tugas paling dekat sebagai selesai (`1`) | Tugas belum selesai diurutkan dari deadline* terdekat di posisi teratas, sedangkan tugas selesai pindah ke bawah | Sesuai harapan | PASS |
| **ST-06** | **NFR-01** (Persistensi Data Otomatis) | Menjalankan aplikasi saat file `data_*.txt` belum ada, menambah data di semua modul, menutup program (`0`), lalu menjalankannya ulang | File `data_matkul.txt`, `data_tugas.txt`, dan `data_jadwal.txt` otomatis dibuat dan seluruh data dipulihkan utuh saat dibuka kembali | Sesuai harapan | PASS |
| **ST-07** | **NFR-02** (Keandalan & Validasi CLI) | Menguji input huruf pada menu angka, simbol terlarang `\|`, teks $> 64$ karakter, desimal koma (`85,5`), serta batas kapasitas `MAKS_MATKUL` (`20`) dan `MAKS_DATA` (`100`) | Input tidak valid ditolak dengan peringatan jelas, `85,5` dikonversi menjadi `85.5`, dan program bebas dari *crash* maupun *buffer overflow* | Sesuai harapan | PASS |

---

## 5. Acceptance Testing / UAT (User Needs)

Pengujian dilakukan dari sudut pandang mahasiswa ITS untuk memverifikasi kesesuaian aplikasi dengan tujuan awal penyelesaian masalah akademik.

| ID Uji | Skenario Kebutuhan Pengguna | Langkah Pengujian | Kriteria Penerimaan | Status |
| :--- | :--- | :--- | :--- | :--- |
| **UAT-01** | Pemantauan progres IPS tengah semester | Menginput 5 mata kuliah semester aktif dengan nilai Tugas, Kuis, dan ETS terisi sementara EAS `-1`, lalu membuka menu `2` | Mahasiswa dapat melihat prediksi IPS sementara secara instan beserta rincian huruf mutu tiap matkul | PASS |
| **UAT-02** | Perencanaan target nilai menjelang EAS | Menjalankan menu `3` (*Simulasi target IPS*) dengan target `3.75` pada data `UAT-01` | Mahasiswa mengetahui secara jelas berapa nilai minimal EAS yang perlu dikejar pada tiap mata kuliah | PASS |
| **UAT-03** | Pengelolaan jadwal evaluasi & prioritas tugas | Menambahkan jadwal kuis/ETS/EAS (menu `4`) serta beberapa tugas dengan tenggat acak (menu `5`), lalu menandai 1 tugas selesai | Jadwal tampil urut kronologis dan tugas paling mendesak selalu muncul di urutan teratas serta di menu utama | PASS |

---

## 6. Kesimpulan Pengujian

* **Total Test Case:** 20 skenario (`6` unit test, `4` Integration Test, `7` System Test, `3` scceptance Test)
* **% Kelulusan:** 20 / 20 (`100% PASS`)
* **Status :** aplikasi siap digunakan dan dipublikasikan.