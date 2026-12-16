# PMPL-Final-Kelompok-15

# 🎓 ITS Academic Progress & Task Tracker (CLI)

Software berbasis **Command Line Interface (CLI)** yang ditulis dalam bahasa C untuk membantu mahasiswa Institut Teknologi Sepuluh Nopember (ITS) memantau progres nilai mata kuliah, memprediksi Indeks Prestasi Semester (IPS), melakukan simulasi target nilai untuk dicapai mahasiswa, serta mengelola jadwal deadline tugas dan ujian yang akan datang.

---

## 👥 Tim Pengembang (Kelompok 15)

| Nama Anggota | NRP | Peran & Tanggung Jawab |
| :--- | :--- | :--- |
| **Hizkya Jozze Immanuel Anjello** | `5053261026` | Project Planning, Requirements, Use Case, ERD & Flowchart |
| **Damianus Aria Septiantoro** | `5052161049` | Design, Source Code, Testing|

---

## 🎯 Latar Belakang Masalah

Banyak mahasiswa ITS memiliki target IPK tinggi di awal perkuliahan, namun sering kali gagal mencapainya karena kurangnya *awareness* terhadap nilai mereka selama satu semester. Tak adanya alat yang dapat membantu mereka untuk memantau progres nilai dan deadline tiap pengerjaan Tugas, Kuis, ETS, dan EAS yang menjadi *problem* utama yang diselesaikan oleh program ini.

---

## ✨ Fitur Utama

1. **Manajemen Mata Kuliah & Komponen Nilai**
   * Menambah, melihat, memperbarui nilai per komponen, dan menghapus data mata kuliah (maksimal `20` mata kuliah, `1–6` SKS).
   * Mengelola nilai dan persentase bobot komponen (**Tugas, Kuis, ETS, EAS**) dengan validasi total bobot tepat `100%`. Komponen yang belum dinilai ditandai dengan `-1` agar tidak memengaruhi perhitungan sementara.
   * Menghapus mata kuliah beserta seluruh tugas dan jadwal yang terkait dengan kode mata kuliah tersebut.
2. **Kalkulasi Perkiraan IP Semester (IPS)**
   * Menghitung nilai akhir tiap mata kuliah berdasarkan proporsi bobot komponen yang sudah terisi.
   * Konversi otomatis ke skala indeks resmi ITS (`A > 85`, `AB > 75`, `B > 65`, `BC > 60`, `C > 55`, `D > 40`, `E <= 40`) dan menghitung IPS tertimbang SKS.
3. **Simulasi & Evaluasi Target IPS**
   * Membandingkan prediksi IPS saat ini dengan target IPS (`0.00–4.00`) yang diinginkan mahasiswa.
   * Menghitung skor rata-rata minimal yang harus diraih pada komponen evaluasi tersisa (seperti ETS/EAS) serta mendeteksi apabila target sudah aman atau tidak mungkin tercapai (`> 100`).
4. **Manajemen Jadwal Kegiatan Penting**
   * Mencatat jadwal evaluasi akademik (**Kuis, ETS, EAS**) beserta catatan tambahan opsional yang terhubung dengan kode mata kuliah.
   * Menampilkan daftar jadwal secara terurut kronologis (`yyyy-mm-dd`) dan menghapus jadwal berdasarkan ID.
5. **Manajemen & Prioritas Tugas Otomatis**
   * Mencatat tugas beserta tanggal deadline (`yyyy-mm-dd`), menandai status selesai, dan menghapus tugas berdasarkan ID.
   * Mengurutkan daftar tugas secara otomatis: tugas yang belum selesai diprioritaskan di atas berdasarkan **deadline terdekat**, sedangkan tugas yang sudah selesai dipindahkan ke bagian bawah.
6. **Persistensi Data Otomatis & Validasi Input Ketat**
   * Seluruh perubahan data otomatis disimpan ke file teks lokal (`data_matkul.txt`, `data_tugas.txt`, `data_jadwal.txt`).

---

## Requirement untuk menjalankan Program

Pastikan perangkat sudah terpasang **compiler GCC** dan IDE untuk melakukan *compile* dan menjalankan file C seperti **Code::Blocks**, **Dev-C++**, atau **Visual Studio Code**.

1. Buka file source code `itsmanagement.c` di IDE yang sudah terinstal
2. Lakukan *compile* dan jalankan program.

## 📖 Cara Menggunakan Program

Saat program dijalankan, layar utama akan menampilkan menu seperti berikut:

```text
|| ITS Academic Progress & Task Tracker (CLI) ||

Prediksi IP Semester   : 3.64 (18 sks)
Tugas Terdekat         : laporan fp pmpl (2026-12-13)

1. Manajemen mata kuliah & komponen nilai
2. Hitung Perkiraan IPS
3. Simulasi Target IPS
3. Manajemen jadwal kegiatan penting
4. Manajemen & prioritas tugas
0. Keluar

Pilih menu [0-4]: 
```

* **Menu `1` — Kelola Mata Kuliah & Komponen Nilai:**
  * `1` (Tambah): Input kode matkul, nama matkul, SKS (`1–6`), bobot komponen (`Tugas`, `Kuis`, `ETS`, `EAS` dengan **total wajib `100%`**), dan nilai (`0–100`, ketik **`-1`** jika nilai belum keluar).
  * `2` (Lihat): Menampilkan rincian bobot dan nilai semua mata kuliah.
  * `3` (Ubah nilai): Memperbarui nilai komponen mata kuliah tertentu.
  * `4` (Hapus): Menghapus mata kuliah beserta tugas dan jadwal yang terhubung dengannya.
* **Menu `2` — Hitung Perkiraan IPS:** Menampilkan nilai akhir sementara tiap mata kuliah, konversi huruf mutu ITS, dan perkiraan IPS tertimbang SKS.
* **Menu `3` — Simulasi Target IPS:** Masukkan target IPS (`0.00–4.00`) untuk melihat nilai rata-rata minimal yang harus diraih pada komponen yang masih kosong (`-1`).
* **Menu `4` — Kelola Jadwal Penting:** Tambah (`1`), lihat jadwal terurut kronologis (`2`), atau hapus (`3`) jadwal `kuis`, `ets`, dan `eas`.
* **Menu `5` — Kelola & Urutkan Tugas:** Tambah (`1`), lihat daftar tugas prioritas deadline terdekat (`2`), tandai tugas selesai (`3`), atau hapus tugas (`4`).
* **Menu `0` — Keluar:** Menutup program dengan aman (seluruh perubahan data sudah tersimpan otomatis).

## 📂 Struktur Direktori Proyek

```text
├── itsmanagement.c             # Kode sumber utama aplikasi CLI
├── data_matkul.txt             # File penyimpanan lokal data mata kuliah, bobot & nilai
├── data_tugas.txt              # File penyimpanan lokal daftar tugas & status selesai
├── data_jadwal.txt             # File penyimpanan lokal jadwal kuis, ETS & EAS
├── tests/
│   ├── test_unit.c             # Pengujian unit terisolasi (<assert.h>)
│   └── skenario_input.txt      # Skenario input otomatis untuk System Testing
└── docs/
    ├── 01_plan.md              # Rencana kerja & pembagian tugas tim
    ├── 02_requirement.md       # Spesifikasi Functional & Non-Functional Requirements
    ├── 03a_usecase.md          # Diagram & deskripsi Use Case
    ├── 03b_ERD.md              # Entity Relationship Diagram &   skema penyimpanan
    ├── 03c_flowchart.md        # Flowchart alur utama aplikasi
    ├── 04_design.md            # Desain struktur data, format file & UI CLI
    └── 06_testing.md           # Laporan pengujian perangkat lunak (SDLC V-Model)
```