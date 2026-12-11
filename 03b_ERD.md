# Entity Relationship Diagram (ERD)

```mermaid
erDiagram
    MATA_KULIAH ||--o{ TUGAS : "memiliki"
    MATA_KULIAH ||--o{ JADWAL_KEGIATAN : "memiliki"

    MATA_KULIAH {
        string kode_matkul PK
        string nama_matkul
        int sks
        float nilai_tugas
        float bobot_tugas
        float nilai_kuis
        float bobot_kuis
        float nilai_ets
        float bobot_ets
        float nilai_eas
        float bobot_eas
    }

    TUGAS {
        int id_tugas PK
        string kode_matkul FK
        string judul_tugas
        string deadline
        int status_selesai
    }

    JADWAL_KEGIATAN {
        int id_jadwal PK
        string kode_matkul FK
        string jenis_kegiatan
        string tanggal
        string catatan
    }
```

## Pemetaan ke File Penyimpanan C
* `MATA_KULIAH` disimpan ke `data_matkul.txt` dengan pemisah tanda pipa (`|`).
* `TUGAS` disimpan ke `data_tugas.txt` (terhubung ke mata kuliah melalui `kode_matkul`).
* `JADWAL_KEGIATAN` disimpan ke `data_jadwal.txt` (terhubung ke mata kuliah melalui `kode_matkul`).