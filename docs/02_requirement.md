Problem:   
	Selama menjalani perkuliahan di ITS, banyak mahasiswa yang awalnya memiliki ambisi tinggi untuk memiliki IPK yang bagus, tetapi karena berbagai faktor umumnya mahasiswa gagal mencapai keinginan ini, salah satu faktor yang berpengaruh adalah mahasiswa tidak aware dengan kondisi nilainya saat ini, hal ini bisa terjadi karena tidak adanya alat yang memfasilitasi mahasiswa untuk mengecek progress dirinya selama menjalani perkuliahan.

Functional requirement:

1. **Manajemen Mata Kuliah & Komponen Nilai:** Menambah, menampilkan, dan memperbarui data mata kuliah (nama matkul, SKS) beserta komponen nilainya (tugas, kuis, ETS, EAS) dan persentase bobot masing-masing.  
2. **Kalkulasi Perkiraan IP semester:** Menghitung nilai akhir tiap mata kuliah berdasarkan bobot, mengkonversinya ke skala indeks ITS ($A=4.0$ hingga $E=0.0$), serta menampilkan perkiraan IPK saat ini berdasarkan total SKS.  
3. **Simulasi & Evaluasi Target IP:** Membandingkan perkiraan IP saat ini dengan Target IP pengguna, serta menghitung batas nilai minimal yang harus dicapai pada komponen evaluasi tersisa (seperti EAS) agar target nilai mata kuliah terpenuhi.  
4. **Manajemen Jadwal Kegiatan Penting:** Menambah, menampilkan, dan menghapus jadwal evaluasi akademik penting seperti kuis, ETS, dan EAS beserta tanggal pelaksanaannya.  
5. **Manajemen & Prioritas Tugas:** Menambah tugas baru beserta deadline-nya, menandai tugas yang sudah selesai, serta menampilkan daftar tugas aktif yang diurutkan otomatis dari deadline terdekat.  
   

Non-functional requirement:

1. **Persistensi Data Otomatis:** Seluruh perubahan data otomatis disimpan ke file lokal (`.txt`) dan dimuat kembali saat program dijalankan.  
2. **Keandalan Antarmuka CLI:** Berjalan di terminal menggunakan bahasa C dengan validasi input agar program tidak crash saat pengguna salah memasukkan tipe data.

