/* ITS Academic Progress & Task Tracker (CLI)*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAKS_MATKUL 20
#define MAKS_DATA   100

struct MataKuliah {
    char kode[16], nama[64];
    int sks;
    double nilai[4], bobot[4];   /* tugas, kuis, ets, eas. -1 = belum ada */
};

struct Tugas {
    int id, selesai;
    char kode[16], judul[64], deadline[11];
};

struct Jadwal {
    int id;
    char kode[16], jenis[8], tanggal[11], catatan[64];
};

struct MataKuliah matkul[MAKS_MATKUL];
struct Tugas tugas[MAKS_DATA];
struct Jadwal jadwal[MAKS_DATA];
int n_matkul = 0, n_tugas = 0, n_jadwal = 0;

char KOMPONEN[4][8] = {"Tugas", "Kuis", "ETS", "EAS"};

/* tabel konversi ITS, urut dari E sampai A */
char HURUF[7][3]  = {"E", "D", "C", "BC", "B", "AB", "A"};
double INDEKS[7]  = {0.0, 1.0, 2.0, 2.5, 3.0, 3.5, 4.0};
double BATAS[7]   = {0, 40, 55, 60, 65, 75, 85};   /* nilai harus di atas ini */
double MINIMAL[7] = {0, 41, 56, 61, 66, 76, 86};   /* dipakai untuk simulasi */

/* ===================== INPUT & VALIDASI ===================== */

void baca_teks(char pesan[], char hasil[], int ukuran, int boleh_kosong) {
    char buf[256];
    int c;
    while (1) {
        printf("%s", pesan);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            printf("\nInput berakhir, program ditutup.\n");
            exit(0);
        }
        if (strchr(buf, '\n') == NULL) {   /* buang sisa input */
            while ((c = getchar()) != '\n' && c != EOF) {}
        }
        buf[strcspn(buf, "\r\n")] = '\0';

        if ((int)strlen(buf) >= ukuran)
            printf("Terlalu panjang (maks %d karakter).\n", ukuran - 1);
        else if (strchr(buf, '|') != NULL)
            printf("Karakter '|' tidak boleh dipakai.\n");
        else if (!boleh_kosong && strlen(buf) == 0)
            printf("Input tidak boleh kosong.\n");
        else {
            strcpy(hasil, buf);
            return;
        }
    }
}

double baca_angka(char pesan[], double min, double maks) {
    char buf[32], sisa;
    double v;
    while (1) {
        baca_teks(pesan, buf, 32, 0);
        for (int i = 0; buf[i] != '\0'; i++)
            if (buf[i] == ',') buf[i] = '.';
        /* hasil 1 berarti hanya ada angka, tanpa huruf di belakangnya */
        if (sscanf(buf, "%lf %c", &v, &sisa) == 1 && v >= min && v <= maks)
            return v;
        printf("Masukkan angka %g sampai %g.\n", min, maks);
    }
}

int baca_int(char pesan[], int min, int maks) {
    while (1) {
        double v = baca_angka(pesan, min, maks);
        if (v == (int)v) return (int)v;
        printf("Harus bilangan bulat.\n");
    }
}

double baca_nilai(int k) {
    while (1) {
        printf("[%s] ", KOMPONEN[k]);
        double v = baca_angka("Nilai 0-100 (-1 jika belum ada): ", -1, 100);
        if (v == -1 || v >= 0) return v;
        printf("Nilai negatif hanya boleh -1.\n");
    }
}

int tanggal_valid(char s[]) {
    int y, m, d;
    int hari[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (strlen(s) != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (s[i] != '-') return 0;
        } else if (s[i] < '0' || s[i] > '9') return 0;
    }
    sscanf(s, "%d-%d-%d", &y, &m, &d);
    if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) hari[1] = 29;
    return m >= 1 && m <= 12 && d >= 1 && d <= hari[m - 1];
}

void baca_tanggal(char pesan[], char hasil[]) {
    while (1) {
        baca_teks(pesan, hasil, 11, 0);
        if (tanggal_valid(hasil)) return;
        printf("Format harus yyyy-mm-dd dan tanggalnya valid.\n");
    }
}

/* ===================== FILE ===================== */

void simpan_matkul(void) {
    FILE *f = fopen("data_matkul.txt", "w");
    if (f == NULL) { printf("GAGAL menyimpan data matkul!\n"); return; }
    for (int i = 0; i < n_matkul; i++) {
        fprintf(f, "%s|%s|%d", matkul[i].kode, matkul[i].nama, matkul[i].sks);
        for (int k = 0; k < 4; k++)
            fprintf(f, "|%.2f|%.2f", matkul[i].nilai[k], matkul[i].bobot[k]);
        fprintf(f, "\n");
    }
    fclose(f);
}

void simpan_tugas(void) {
    FILE *f = fopen("data_tugas.txt", "w");
    if (f == NULL) { printf("GAGAL menyimpan data tugas!\n"); return; }
    for (int i = 0; i < n_tugas; i++)
        fprintf(f, "%d|%s|%s|%s|%d\n", tugas[i].id, tugas[i].kode,
                tugas[i].judul, tugas[i].deadline, tugas[i].selesai);
    fclose(f);
}

void simpan_jadwal(void) {
    FILE *f = fopen("data_jadwal.txt", "w");
    if (f == NULL) { printf("GAGAL menyimpan data jadwal!\n"); return; }
    for (int i = 0; i < n_jadwal; i++)
        fprintf(f, "%d|%s|%s|%s|%s\n", jadwal[i].id, jadwal[i].kode,
                jadwal[i].jenis, jadwal[i].tanggal, jadwal[i].catatan);
    fclose(f);
}

/* %15[^|] artinya: baca maksimal 15 karakter sampai bertemu '|' */
void muat_data(void) {
    char b[512];
    FILE *f = fopen("data_matkul.txt", "r");
    if (f != NULL) {
        while (n_matkul < MAKS_MATKUL && fgets(b, sizeof(b), f) != NULL) {
            int i = n_matkul;
            if (sscanf(b, "%15[^|]|%63[^|]|%d|%lf|%lf|%lf|%lf|%lf|%lf|%lf|%lf",
                    matkul[i].kode, matkul[i].nama, &matkul[i].sks,
                    &matkul[i].nilai[0], &matkul[i].bobot[0],
                    &matkul[i].nilai[1], &matkul[i].bobot[1],
                    &matkul[i].nilai[2], &matkul[i].bobot[2],
                    &matkul[i].nilai[3], &matkul[i].bobot[3]) == 11)
                n_matkul++;
        }
        fclose(f);
    }
    f = fopen("data_tugas.txt", "r");
    if (f != NULL) {
        while (n_tugas < MAKS_DATA && fgets(b, sizeof(b), f) != NULL) {
            int i = n_tugas;
            if (sscanf(b, "%d|%15[^|]|%63[^|]|%10[^|]|%d", &tugas[i].id,
                    tugas[i].kode, tugas[i].judul, tugas[i].deadline,
                    &tugas[i].selesai) == 5)
                n_tugas++;
        }
        fclose(f);
    }
    f = fopen("data_jadwal.txt", "r");
    if (f != NULL) {
        while (n_jadwal < MAKS_DATA && fgets(b, sizeof(b), f) != NULL) {
            int i = n_jadwal;
            jadwal[i].catatan[0] = '\0';
            if (sscanf(b, "%d|%15[^|]|%7[^|]|%10[^|]|%63[^\r\n]", &jadwal[i].id,
                    jadwal[i].kode, jadwal[i].jenis, jadwal[i].tanggal,
                    jadwal[i].catatan) >= 4)
                n_jadwal++;
        }
        fclose(f);
    }
}

/* ===================== PERHITUNGAN ===================== */

double total_poin(int i) {            /* jumlah nilai x bobot */
    double total = 0;
    for (int k = 0; k < 4; k++)
        if (matkul[i].nilai[k] >= 0)
            total += matkul[i].nilai[k] * matkul[i].bobot[k];
    return total;
}

double bobot_terisi(int i) {          /* jumlah bobot yang sudah dinilai */
    double total = 0;
    for (int k = 0; k < 4; k++)
        if (matkul[i].nilai[k] >= 0) total += matkul[i].bobot[k];
    return total;
}

int tingkat(double nilai) {           /* posisi nilai di tabel konversi */
    int t = 6;
    while (t > 0 && nilai <= BATAS[t] + 0.000001) t--;
    return t;
}

int sks_dinilai(void) {
    int sks = 0;
    for (int i = 0; i < n_matkul; i++)
        if (bobot_terisi(i) > 0) sks += matkul[i].sks;
    return sks;
}

double hitung_ips(void) {
    double total = 0;
    for (int i = 0; i < n_matkul; i++)
        if (bobot_terisi(i) > 0)
            total += INDEKS[tingkat(total_poin(i) / bobot_terisi(i))] * matkul[i].sks;
    if (sks_dinilai() == 0) return 0;
    return total / sks_dinilai();
}

void tampil_ips(void) {
    printf("\n--- PERKIRAAN IPS ---\n");
    for (int i = 0; i < n_matkul; i++) {
        printf("%-10s %-30s %d sks  ", matkul[i].kode, matkul[i].nama, matkul[i].sks);
        if (bobot_terisi(i) > 0) {
            double akhir = total_poin(i) / bobot_terisi(i);
            int t = tingkat(akhir);
            printf("%6.2f  %-2s (%.1f)\n", akhir, HURUF[t], INDEKS[t]);
        } else printf("belum ada nilai\n");
    }
    if (sks_dinilai() > 0)
        printf("Perkiraan IPS: %.2f (%d sks)\n", hitung_ips(), sks_dinilai());
    else printf("Belum ada nilai yang bisa dihitung.\n");
}

/* setiap matkul ditargetkan berindeks >= target, sehingga IPS pasti tercapai */
void simulasi_target(void) {
    if (n_matkul == 0) { printf("Belum ada mata kuliah.\n"); return; }
    double target = baca_angka("Target IPS (0-4): ", 0, 4);
    int t = 0;
    while (t < 6 && INDEKS[t] < target) t++;

    if (sks_dinilai() > 0)
        printf("IPS saat ini %.2f, selisih ke target %+.2f\n",
               hitung_ips(), target - hitung_ips());
    printf("Target nilai akhir tiap matkul: minimal %.0f\n\n", MINIMAL[t]);

    for (int i = 0; i < n_matkul; i++) {
        double sisa = 100 - bobot_terisi(i);
        printf("%-30s: ", matkul[i].nama);
        if (sisa < 0.01) {
            double akhir = total_poin(i) / 100;
            printf("nilai lengkap (%.2f), %s\n", akhir,
                   tingkat(akhir) >= t ? "tercapai" : "tidak tercapai");
        } else {
            double butuh = (MINIMAL[t] * 100 - total_poin(i)) / sisa;
            if (butuh > 100) printf("tidak mungkin tercapai (butuh %.2f)\n", butuh);
            else if (butuh <= 0) printf("sudah aman\n");
            else {
                printf("butuh rata-rata %.2f pada", butuh);
                for (int k = 0; k < 4; k++)
                    if (matkul[i].nilai[k] < 0 && matkul[i].bobot[k] > 0)
                        printf(" %s", KOMPONEN[k]);
                printf("\n");
            }
        }
    }
}

/* ===================== MATA KULIAH ===================== */

int cari_matkul(char kode[]) {
    for (int i = 0; i < n_matkul; i++)
        if (strcmp(matkul[i].kode, kode) == 0) return i;
    return -1;
}

int pilih_matkul(void) {
    char kode[16];
    if (n_matkul == 0) { printf("Belum ada mata kuliah.\n"); return -1; }
    for (int i = 0; i < n_matkul; i++)
        printf("  %-10s %s\n", matkul[i].kode, matkul[i].nama);
    baca_teks("Kode matkul: ", kode, 16, 0);
    int i = cari_matkul(kode);
    if (i < 0) printf("Kode tidak ditemukan.\n");
    return i;
}

void tambah_matkul(void) {
    struct MataKuliah m;
    double total;
    if (n_matkul == MAKS_MATKUL) { printf("Data penuh.\n"); return; }
    baca_teks("Kode matkul: ", m.kode, 16, 0);
    if (cari_matkul(m.kode) >= 0) { printf("Kode sudah dipakai.\n"); return; }
    baca_teks("Nama matkul: ", m.nama, 64, 0);
    m.sks = baca_int("SKS (1-6): ", 1, 6);
    do {
        total = 0;
        for (int k = 0; k < 4; k++) {
            printf("[%s] ", KOMPONEN[k]);
            m.bobot[k] = baca_angka("Bobot (%): ", 0, 100);
            total += m.bobot[k];
        }
        if (total < 99.99 || total > 100.01)
            printf("Total bobot harus 100%% (sekarang %.2f%%).\n", total);
    } while (total < 99.99 || total > 100.01);
    for (int k = 0; k < 4; k++) m.nilai[k] = baca_nilai(k);
    matkul[n_matkul] = m;
    n_matkul++;
    simpan_matkul();
    printf("Mata kuliah tersimpan.\n");
}

void lihat_matkul(void) {
    if (n_matkul == 0) printf("Belum ada mata kuliah.\n");
    for (int i = 0; i < n_matkul; i++) {
        printf("\n[%s] %s (%d sks)\n", matkul[i].kode, matkul[i].nama, matkul[i].sks);
        for (int k = 0; k < 4; k++) {
            printf("  %-5s bobot %5.1f%%  nilai ", KOMPONEN[k], matkul[i].bobot[k]);
            if (matkul[i].nilai[k] < 0) printf("-\n");
            else printf("%.2f\n", matkul[i].nilai[k]);
        }
    }
}

void ubah_nilai(void) {
    int i = pilih_matkul();
    if (i < 0) return;
    int k = baca_int("Komponen (1=Tugas 2=Kuis 3=ETS 4=EAS): ", 1, 4) - 1;
    matkul[i].nilai[k] = baca_nilai(k);
    simpan_matkul();
    printf("Nilai diperbarui.\n");
}

void hapus_matkul(void) {
    int x = pilih_matkul();
    if (x < 0) return;
    if (baca_int("Tugas & jadwalnya ikut terhapus. Yakin? (1=ya 0=batal): ", 0, 1) == 0)
        return;

    /* simpan ulang hanya tugas/jadwal milik matkul lain */
    int n = 0;
    for (int i = 0; i < n_tugas; i++)
        if (strcmp(tugas[i].kode, matkul[x].kode) != 0) tugas[n++] = tugas[i];
    n_tugas = n;
    n = 0;
    for (int i = 0; i < n_jadwal; i++)
        if (strcmp(jadwal[i].kode, matkul[x].kode) != 0) jadwal[n++] = jadwal[i];
    n_jadwal = n;

    for (int i = x; i < n_matkul - 1; i++) matkul[i] = matkul[i + 1];
    n_matkul--;
    simpan_matkul();
    simpan_tugas();
    simpan_jadwal();
    printf("Mata kuliah dihapus.\n");
}

void menu_matkul(void) {
    int p;
    do {
        printf("\n--- MATA KULIAH ---\n1. Tambah\n2. Lihat\n3. Ubah nilai\n4. Hapus\n0. Kembali\n");
        p = baca_int("Pilih: ", 0, 4);
        if (p == 1) tambah_matkul();
        else if (p == 2) lihat_matkul();
        else if (p == 3) ubah_nilai();
        else if (p == 4) hapus_matkul();
    } while (p != 0);
}

/* ===================== JADWAL ===================== */

void urutkan_jadwal(void) {           /* bubble sort berdasarkan tanggal */
    for (int i = 0; i < n_jadwal - 1; i++)
        for (int j = 0; j < n_jadwal - 1 - i; j++)
            if (strcmp(jadwal[j].tanggal, jadwal[j + 1].tanggal) > 0) {
                struct Jadwal temp = jadwal[j];
                jadwal[j] = jadwal[j + 1];
                jadwal[j + 1] = temp;
            }
}

void lihat_jadwal(void) {
    if (n_jadwal == 0) printf("Belum ada jadwal.\n");
    urutkan_jadwal();
    for (int i = 0; i < n_jadwal; i++)
        printf("#%-3d %s  %-4s %-10s %s\n", jadwal[i].id, jadwal[i].tanggal,
               jadwal[i].jenis, jadwal[i].kode, jadwal[i].catatan);
}

void tambah_jadwal(void) {
    char jenis[3][8] = {"kuis", "ets", "eas"};
    struct Jadwal j;
    if (n_jadwal == MAKS_DATA) { printf("Data penuh.\n"); return; }
    int m = pilih_matkul();
    if (m < 0) return;
    strcpy(j.kode, matkul[m].kode);
    strcpy(j.jenis, jenis[baca_int("Jenis (1=kuis 2=ets 3=eas): ", 1, 3) - 1]);
    baca_tanggal("Tanggal (yyyy-mm-dd): ", j.tanggal);
    baca_teks("Catatan (boleh kosong): ", j.catatan, 64, 1);
    j.id = 1;
    for (int i = 0; i < n_jadwal; i++)
        if (jadwal[i].id >= j.id) j.id = jadwal[i].id + 1;
    jadwal[n_jadwal] = j;
    n_jadwal++;
    simpan_jadwal();
    printf("Jadwal tersimpan.\n");
}

void hapus_jadwal(void) {
    lihat_jadwal();
    if (n_jadwal == 0) return;
    int id = baca_int("ID yang dihapus (0=batal): ", 0, 1000000);
    if (id == 0) return;
    for (int x = 0; x < n_jadwal; x++)
        if (jadwal[x].id == id) {
            for (int i = x; i < n_jadwal - 1; i++) jadwal[i] = jadwal[i + 1];
            n_jadwal--;
            simpan_jadwal();
            printf("Jadwal dihapus.\n");
            return;
        }
    printf("ID tidak ditemukan.\n");
}

void menu_jadwal(void) {
    int p;
    do {
        printf("\n--- JADWAL PENTING ---\n1. Tambah\n2. Lihat\n3. Hapus\n0. Kembali\n");
        p = baca_int("Pilih: ", 0, 3);
        if (p == 1) tambah_jadwal();
        else if (p == 2) lihat_jadwal();
        else if (p == 3) hapus_jadwal();
    } while (p != 0);
}

/* ===================== TUGAS ===================== */

/* bubble sort: yang belum selesai di atas, lalu deadline terdekat */
void urutkan_tugas(void) {
    for (int i = 0; i < n_tugas - 1; i++)
        for (int j = 0; j < n_tugas - 1 - i; j++) {
            int a = tugas[j].selesai, b = tugas[j + 1].selesai;
            if (a > b || (a == b && strcmp(tugas[j].deadline, tugas[j + 1].deadline) > 0)) {
                struct Tugas temp = tugas[j];
                tugas[j] = tugas[j + 1];
                tugas[j + 1] = temp;
            }
        }
}

void lihat_tugas(void) {
    urutkan_tugas();
    printf("\nDaftar tugas:\n");
    if (n_tugas == 0) printf("Tidak ada.\n");
    for (int i = 0; i < n_tugas; i++)
        printf("#%-3d %s  %-10s %s %s\n", tugas[i].id, tugas[i].deadline,
               tugas[i].kode, tugas[i].judul, tugas[i].selesai ? "(selesai)" : "");
}

void tambah_tugas(void) {
    struct Tugas t;
    if (n_tugas == MAKS_DATA) { printf("Data penuh.\n"); return; }
    int m = pilih_matkul();
    if (m < 0) return;
    strcpy(t.kode, matkul[m].kode);
    baca_teks("Judul tugas: ", t.judul, 64, 0);
    baca_tanggal("Deadline (yyyy-mm-dd): ", t.deadline);
    t.selesai = 0;
    t.id = 1;
    for (int i = 0; i < n_tugas; i++)
        if (tugas[i].id >= t.id) t.id = tugas[i].id + 1;
    tugas[n_tugas] = t;
    n_tugas++;
    simpan_tugas();
    lihat_tugas();
}

/* hapus = 0: tandai selesai, hapus = 1: hapus tugas */
void proses_tugas(int hapus) {
    lihat_tugas();
    int id = baca_int("ID tugas (0=batal): ", 0, 1000000);
    if (id == 0) return;
    for (int x = 0; x < n_tugas; x++)
        if (tugas[x].id == id) {
            if (hapus) {
                for (int i = x; i < n_tugas - 1; i++) tugas[i] = tugas[i + 1];
                n_tugas--;
            } else tugas[x].selesai = 1;
            simpan_tugas();
            printf("Berhasil.\n");
            return;
        }
    printf("ID tidak ditemukan.\n");
}

void menu_tugas(void) {
    int p;
    lihat_tugas();
    do {
        printf("\n--- TUGAS ---\n1. Tambah\n2. Lihat\n3. Tandai selesai\n4. Hapus\n0. Kembali\n");
        p = baca_int("Pilih: ", 0, 4);
        if (p == 1) tambah_tugas();
        else if (p == 2) lihat_tugas();
        else if (p == 3) proses_tugas(0);
        else if (p == 4) proses_tugas(1);
    } while (p != 0);
}

/* ===================== MENU UTAMA ===================== */

void tampil_menu(void) {
    printf("\n|| ITS Academic Progress & Task Tracker (CLI) ||\n\n");
    if (sks_dinilai() > 0)
        printf("Prediksi IP Semester : %.2f (%d sks)\n", hitung_ips(), sks_dinilai());
    else printf("Prediksi IP Semester : -\n");
    urutkan_tugas();
    if (n_tugas > 0 && tugas[0].selesai == 0)
        printf("Tugas Terdekat       : %s (%s)\n", tugas[0].judul, tugas[0].deadline);
    else printf("Tugas Terdekat       : -\n");
    printf("\n1. Kelola mata kuliah & komponen nilai\n"
           "2. Hitung perkiraan IPS\n"
           "3. Simulasi target IPS\n"
           "4. Kelola jadwal penting\n"
           "5. Kelola & urutkan tugas\n"
           "0. Keluar\n\n");
}

int main(void) {
    int p;
    muat_data();
    do {
        tampil_menu();
        p = baca_int("Pilih menu [0-5]: ", 0, 5);
        if (p == 1) menu_matkul();
        else if (p == 2) tampil_ips();
        else if (p == 3) simulasi_target();
        else if (p == 4) menu_jadwal();
        else if (p == 5) menu_tugas();
    } while (p != 0);
    printf("Sampai jumpa!\n");
    return 0;
}