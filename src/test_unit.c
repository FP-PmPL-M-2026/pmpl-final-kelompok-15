#include <assert.h>
#include <math.h>
#define main app_main
#include "../itsmanagement.c"
#undef main

void uji_validasi_tanggal(void)
{
    assert(tanggal_valid("2024-02-29") == 1);
    assert(tanggal_valid("2026-02-29") == 0);
    assert(tanggal_valid("2026-04-31") == 0);
    assert(tanggal_valid("2026-13-01") == 0);
    assert(tanggal_valid("2026-00-10") == 0);
    assert(tanggal_valid("15-12-2026") == 0);
    assert(tanggal_valid("2026-12-1") == 0);
}

void uji_konversi_nilai(void)
{
    assert(tingkat(0.0) == 0);
    assert(tingkat(40.0) == 0);
    assert(tingkat(40.5) == 1);
    assert(tingkat(55.0) == 1);
    assert(tingkat(55.5) == 2);
    assert(tingkat(60.5) == 3);
    assert(tingkat(65.5) == 4);
    assert(tingkat(75.5) == 5);
    assert(tingkat(85.0) == 5);
    assert(tingkat(85.5) == 6);
    assert(tingkat(100.0) == 6);
}

void uji_kalkulasi_ips(void)
{
    n_matkul = 0;
    assert(sks_dinilai() == 0);
    assert(fabs(hitung_ips() - 0.0) < 0.001);

    n_matkul = 1;
    strcpy(matkul[0].kode, "IF234100");
    strcpy(matkul[0].nama, "Kalkulus");
    matkul[0].sks = 3;
    for (int k = 0; k < 4; k++)
    {
        matkul[0].bobot[k] = 25;
        matkul[0].nilai[k] = -1;
    }
    assert(sks_dinilai() == 0);
    assert(fabs(hitung_ips() - 0.0) < 0.001);

    n_matkul = 2;
    strcpy(matkul[0].kode, "IF234101");
    strcpy(matkul[0].nama, "Dasar Pemrograman");
    matkul[0].sks = 3;
    matkul[0].bobot[0] = 20;
    matkul[0].nilai[0] = 90;
    matkul[0].bobot[1] = 10;
    matkul[0].nilai[1] = 80;
    matkul[0].bobot[2] = 30;
    matkul[0].nilai[2] = -1;
    matkul[0].bobot[3] = 40;
    matkul[0].nilai[3] = -1;

    strcpy(matkul[1].kode, "IF234102");
    strcpy(matkul[1].nama, "Sistem Digital");
    matkul[1].sks = 2;
    matkul[1].bobot[0] = 25;
    matkul[1].nilai[0] = 70;
    matkul[1].bobot[1] = 25;
    matkul[1].nilai[1] = 70;
    matkul[1].bobot[2] = 25;
    matkul[1].nilai[2] = 70;
    matkul[1].bobot[3] = 25;
    matkul[1].nilai[3] = 70;

    assert(fabs(bobot_terisi(0) - 30.0) < 0.001);
    assert(fabs(total_poin(0) - 2600.0) < 0.001);
    assert(sks_dinilai() == 5);
    assert(fabs(hitung_ips() - 3.60) < 0.001);
}

void uji_pencarian_dan_pengurutan(void)
{
    n_matkul = 2;
    strcpy(matkul[0].kode, "IF234101");
    strcpy(matkul[1].kode, "IF234102");
    assert(cari_matkul("IF234101") == 0);
    assert(cari_matkul("IF234102") == 1);
    assert(cari_matkul("IF999999") == -1);

    n_tugas = 3;
    tugas[0].id = 1;
    tugas[0].selesai = 1;
    strcpy(tugas[0].deadline, "2026-12-01");

    tugas[1].id = 2;
    tugas[1].selesai = 0;
    strcpy(tugas[1].deadline, "2026-12-25");

    tugas[2].id = 3;
    tugas[2].selesai = 0;
    strcpy(tugas[2].deadline, "2026-12-18");

    urutkan_tugas();
    assert(tugas[0].id == 3);
    assert(tugas[1].id == 2);
    assert(tugas[2].id == 1);

    n_jadwal = 2;
    jadwal[0].id = 1;
    strcpy(jadwal[0].tanggal, "2026-12-22");
    jadwal[1].id = 2;
    strcpy(jadwal[1].tanggal, "2026-12-17");

    urutkan_jadwal();
    assert(jadwal[0].id == 2);
    assert(jadwal[1].id == 1);
}

int main(void)
{
    uji_validasi_tanggal();
    uji_konversi_nilai();
    uji_kalkulasi_ips();
    uji_pencarian_dan_pengurutan();
    printf("Semua unit test berhasil (PASS)!\n");
    return 0;
}