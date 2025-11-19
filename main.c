#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char plat[20];
    char jenis[20];
    int tahun;
} Kendaraan;

void tambahData();
void lihatData();
void ubahData();
void hapusData();

void tambahData() {
    FILE *fp = fopen("kendaraan.dat", "ab");
    Kendaraan k;

    printf("\n*** Tambah Data Kendaraan ***\n");

    while (1) {
        printf("ID Kendaraan : ");
        scanf("%d", &k.id);

        if (k.id == 9999) break;

        printf("Nomor Plat : ");
        fflush(stdin); gets(k.plat);

        printf("Jenis Kendaraan : ");
        gets(k.jenis);

        printf("Tahun Produksi : ");
        scanf("%d", &k.tahun);

        fwrite(&k, sizeof(Kendaraan), 1, fp);
        printf("\n");
    }

    fclose(fp);
}

void lihatData() {
    FILE *fp = fopen("kendaraan.dat", "rb");
    Kendaraan k;

    printf("\n*** Lihat Data Kendaraan ***\n");

    if (!fp) {
        printf("Belum ada data!\n");
        return;
    }

    while (fread(&k, sizeof(Kendaraan), 1, fp)) {
        printf("\nID Kendaraan : %d\n", k.id);
        printf("Nomor Plat   : %s\n", k.plat);
        printf("Jenis        : %s\n", k.jenis);
        printf("Tahun        : %d\n", k.tahun);
    }

    fclose(fp);
}

void ubahData() {
    FILE *fp = fopen("kendaraan.dat", "rb+");
    Kendaraan k;
    int id, found = 0;

    printf("\n*** Ubah Data Kendaraan ***\n");
    printf("ID Kendaraan : ");
    scanf("%d", &id);

    while (fread(&k, sizeof(Kendaraan), 1, fp)) {
        if (k.id == id) {
            found = 1;
            printf("\nMasukkan nomor plat baru : ");
            fflush(stdin); gets(k.plat);

            fseek(fp, -sizeof(Kendaraan), SEEK_CUR);
            fwrite(&k, sizeof(Kendaraan), 1, fp);

            printf("Data Kendaraan berhasil diperbaharui!\n");
            break;
        }
    }

    if (!found)
        printf("\nData Kendaraan dengan ID %d tidak ditemukan!\n", id);

    fclose(fp);
}

void hapusData() {
    FILE *fp = fopen("kendaraan.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    Kendaraan k;
    int id, found = 0;

    printf("\n*** Hapus Data Kendaraan ***\n");
    printf("ID Kendaraan : ");
    scanf("%d", &id);

    while (fread(&k, sizeof(Kendaraan), 1, fp)) {
        if (k.id == id) {
            found = 1;
            continue; // Skip → berarti dihapus
        }
        fwrite(&k, sizeof(Kendaraan), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("kendaraan.dat");
    rename("temp.dat", "kendaraan.dat");

    if (found)
        printf("Data berhasil dihapus!\n");
    else
        printf("ID tidak ditemukan!\n");
}

int main() {
    int menu;

    while (1) {
        printf("\n****** DATA KENDARAAN ******\n");
        printf("[1] Tambah Data Kendaraan\n");
        printf("[2] Lihat Data Kendaraan\n");
        printf("[3] Ubah Data Kendaraan\n");
        printf("[4] Hapus Data Kendaraan\n");
        printf("[5] Keluar Program\n");
        printf("Pilih Menu : ");
        scanf("%d", &menu);

        switch (menu) {
            case 1: tambahData(); break;
            case 2: lihatData(); break;
            case 3: ubahData(); break;
            case 4: hapusData(); break;
            case 5: exit(0);
            default: printf("Menu tidak valid!\n");
        }
    }
}
