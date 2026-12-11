# Flowchart Alur Utama Program CLI

```mermaid
flowchart TD
    Mulai([Mulai]) --> MuatData[/Muat Data dari File Lokal/]
    MuatData --> TampilMenu[/Tampilkan Menu Utama CLI/]
    TampilMenu --> InputPilih[/Input Pilihan Menu/]

    InputPilih --> CekMenu{Pilihan Menu?}

    CekMenu -->|1| Menu1[Kelola Matkul & Nilai]
    CekMenu -->|2| Menu2[Hitung Perkiraan IPS]
    CekMenu -->|3| Menu3[Simulasi Target IPS]
    CekMenu -->|4| Menu4[Kelola Jadwal Penting]
    CekMenu -->|5| Menu5[Kelola & Urutkan Tugas]
    CekMenu -->|0| Selesai([Selesai])
    CekMenu -->|Lainnya| PesanError[/Tampilkan Pesan Input Tidak Valid/]

    Menu1 --> AutoSave[/Simpan Otomatis ke File/]
    Menu4 --> AutoSave
    Menu5 --> AutoSave

    AutoSave --> TampilMenu
    Menu2 --> TampilMenu
    Menu3 --> TampilMenu
    PesanError --> TampilMenu
```