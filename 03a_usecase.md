# Use Case Diagram - Aplikasi Manajemen Akademik ITS
```mermaid
flowchart LR
    Mahasiswa(["Mahasiswa ITS"])

    subgraph Sistem ["Aplikasi CLI Manajemen Akademik ITS"]
        UC1(["1. Kelola Mata Kuliah & Komponen Nilai"])
        UC2(["2. Hitung Perkiraan IPS"])
        UC3(["3. Simulasi Target IPS"])
        UC4(["4. Kelola Jadwal Penting (Kuis/ETS/EAS)"])
        UC5(["5. Kelola & Urutkan Deadline Tugas"])
        UC6(["Simpan & Muat Data Otomatis ke File"])
    end

    Mahasiswa --> UC1
    Mahasiswa --> UC2
    Mahasiswa --> UC3
    Mahasiswa --> UC4
    Mahasiswa --> UC5

    UC1 -.->|include| UC6
    UC4 -.->|include| UC6
    UC5 -.->|include| UC6
```

* **UC1 - Kelola Mata Kuliah & Komponen Nilai:** Mahasiswa menambah, melihat, atau memperbarui data mata kuliah (kode, nama, SKS) beserta nilai dan bobot Tugas, Kuis, ETS, dan EAS.
* **UC2 - Hitung Perkiraan IPS:** Sistem mengonversi nilai akhir tiap mata kuliah ke indeks ITS (A hingga E) dan menghitung perkiraan IPS semester berjalan.
* **UC3 - Simulasi Target IPS:** Mahasiswa memasukkan target IPS, lalu sistem menampilkan selisih capaian dan skor minimal yang harus diraih pada komponen yang belum dinilai (seperti EAS).
* **UC4 - Kelola Jadwal Penting:** Mahasiswa mencatat, melihat, dan menghapus jadwal evaluasi penting (kuis, ETS, EAS).
* **UC5 - Kelola & Urutkan Deadline Tugas:** Mahasiswa mencatat tugas, menandai status selesai, dan melihat daftar tugas aktif yang diurutkan dari deadline terdekat.