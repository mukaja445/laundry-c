#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BATAS_BERAT_DISKON 5.0f
#define TAKARAN_DETERJEN_PER_KG 10.0f
#define NAMA_FILE_DETERJEN "stok_deterjen.txt"
#define MAX 100
#define TARIF_CUCI_KERING 5000
#define TARIF_CUCI_SETRIKA 7000
#define TARIF_EXPRESS 10000
#define PERSEN_DISKON 10
#define NAMA_FILE "data_laundry.txt"
#define STATUS_BELUM "Belum Proses"
#define STATUS_SELESAI "Selesai"

typedef struct {
    char id[10];
    char nama[50];
    char noTelp[20];
    char jenisLayanan[20];
    float berat;
    int totalBiaya;
    char status[20];
} Transaksi;

// Modul Bagian 1 (Fajri)
void muatDataDariFile(Transaksi data[], int *n);
void simpanDataKeFile(Transaksi data[], int n, int *berhasil);
void generateID(int n, char idBaru[]);

// Modul perhitungan & rekapitulasi
float hitungTotalBerat(Transaksi data[], int n);
int hitungTransaksiDiskon(Transaksi data[], int n);
int hitungTotalPendapatan(Transaksi data[], int n);
void cetakRekapitulasi(Transaksi data[], int n, float stokDeterjen);

// Modul manajemen deterjen
void muatStokDeterjen(float *stok);
void simpanStokDeterjen(float stok, int *berhasil);
float hitungKebutuhanDeterjen(float berat);
int tambahStokDeterjen(float *stok, float jumlah);
int kurangiStokDeterjen(float *stok, float kebutuhan);
void kelolaDeterjen(float *stok);

int main(void) {
    Transaksi data[MAX];
    int jumlahData = 0;
    float stokDeterjen = 0.0f;
    int pilihan = 0;
    int statusScan;
    int ch;

    muatDataDariFile(data, &jumlahData);
    muatStokDeterjen(&stokDeterjen);

    do {
        clearScreen();
        tampilkanMenuUtama();
        printf("Pilih menu [1-4]: ");
        statusScan = scanf("%d", &pilihan);

        if (statusScan == EOF) {
            pilihan = 4;
            printf("Input berakhir. Keluar program.\n");
        } else {
            if (statusScan != 1) {
                pilihan = 0;
            }
            while ((ch = getchar()) != '\n' && ch != EOF);

            if (pilihan == 1) {
                clearScreen();
                inputTransaksi(data, &jumlahData, &stokDeterjen);
                jedaLayar();
            } else if (pilihan == 2) {
                kelolaMenuCetak(data, jumlahData);
            } else if (pilihan == 3) {
                clearScreen();
                kelolaDeterjen(&stokDeterjen);
                jedaLayar();
            } else if (pilihan == 4) {
                printf("Terima kasih telah menggunakan Aplikasi Laundry.\n");
            } else {
                printf("Error: Pilihan tidak valid! Masukkan angka 1, 2, 3, atau 4.\n");
                jedaLayar();
            }
        }
    } while (pilihan != 4);

    return 0;
}

void muatDataDariFile(Transaksi data[], int *n) {
    FILE *fp;
    char baris[256];
    int terbaca;

    *n = 0;
    fp = fopen(NAMA_FILE, "r");
    if (fp == NULL) {
        fp = fopen(NAMA_FILE, "w");
        if (fp != NULL) {
            fclose(fp);
        }
        return;
    }

    while (*n < MAX && fgets(baris, sizeof(baris), fp) != NULL) {
        terbaca = sscanf(baris, "%9[^|]|%49[^|]|%19[^|]|%19[^|]|%f|%d|%19[^\r\n]",
                         data[*n].id,
                         data[*n].nama,
                         data[*n].noTelp,
                         data[*n].jenisLayanan,
                         &data[*n].berat,
                         &data[*n].totalBiaya,
                         data[*n].status);
        if (terbaca == 7) {
            (*n)++;
        } else if (terbaca == 6) {
            strcpy(data[*n].status, STATUS_BELUM);
            (*n)++;
        }
    }

    fclose(fp);
}

void simpanDataKeFile(Transaksi data[], int n, int *berhasil) {
    FILE *fp;
    int i;

    fp = fopen(NAMA_FILE, "w");
    if (fp == NULL) {
        *berhasil = 0;
        return;
    }

    for (i = 0; i < n; i++) {
        fprintf(fp, "%s|%s|%s|%s|%.2f|%d|%s\n",
                data[i].id,
                data[i].nama,
                data[i].noTelp,
                data[i].jenisLayanan,
                data[i].berat,
                data[i].totalBiaya,
                data[i].status);
    }

    fclose(fp);
    *berhasil = 1;
}

void generateID(int n, char idBaru[]) {
    sprintf(idBaru, "L%03d", n + 1);
}

float hitungTotalBerat(Transaksi data[], int n) {
    int i;
    float total = 0.0f;
    for (i = 0; i < n; i++) {
        total += data[i].berat;
    }
    return total;
}

int hitungTransaksiDiskon(Transaksi data[], int n) {
    int i;
    int jumlahDiskon = 0;
    for (i = 0; i < n; i++) {
        if (data[i].berat > BATAS_BERAT_DISKON) {
            jumlahDiskon++;
        }
    }
    return jumlahDiskon;
}

int hitungTotalPendapatan(Transaksi data[], int n) {
    int i;
    int totalPendapatan = 0;
    for (i = 0; i < n; i++) {
        totalPendapatan += data[i].totalBiaya;
    }
    return totalPendapatan;
}

void cetakRekapitulasi(Transaksi data[], int n, float stokDeterjen) {
    float totalBerat = hitungTotalBerat(data, n);
    int jmlDiskon = hitungTransaksiDiskon(data, n);
    int totalPendapatan = hitungTotalPendapatan(data, n);

    printf("\n=================================\n");
    printf("   REKAPITULASI TRANSAKSI LAUNDRY\n");
    printf("=================================\n");
    printf("Jumlah Transaksi          : %d\n", n);
    printf("Total Berat Cucian        : %.2f kg\n", totalBerat);
    printf("Transaksi Mendapat Diskon : %d\n", jmlDiskon);
    printf("Total Pendapatan          : Rp %d\n", totalPendapatan);
    printf("Sisa Stok Deterjen        : %.2f gram\n", stokDeterjen);
    printf("=================================\n");
}

void muatStokDeterjen(float *stok) {
    FILE *fp = fopen(NAMA_FILE_DETERJEN, "r");
    if (fp == NULL) {
        *stok = 0.0f;
        fp = fopen(NAMA_FILE_DETERJEN, "w");
        if (fp != NULL) {
            fprintf(fp, "%.2f\n", *stok);
            fclose(fp);
        }
        return;
    }
    if (fscanf(fp, "%f", stok) != 1 || *stok < 0.0f) {
        *stok = 0.0f;
    }
    fclose(fp);
}

void simpanStokDeterjen(float stok, int *berhasil) {
    FILE *fp = fopen(NAMA_FILE_DETERJEN, "w");
    if (fp == NULL) {
        *berhasil = 0;
        return;
    }
    fprintf(fp, "%.2f\n", stok);
    fclose(fp);
    *berhasil = 1;
}

float hitungKebutuhanDeterjen(float berat) {
    return berat * TAKARAN_DETERJEN_PER_KG;
}

int tambahStokDeterjen(float *stok, float jumlah) {
    if (jumlah <= 0.0f) {
        return 0;
    }
    *stok += jumlah;
    return 1;
}

int kurangiStokDeterjen(float *stok, float kebutuhan) {
    if (*stok < kebutuhan) {
        return 0;
    }
    *stok -= kebutuhan;
    return 1;
}

void kelolaDeterjen(float *stok) {
    int pilih = 0;
    int sukses = 0;
    float tambah = 0.0f;
    int ch;

    printf("\n=================================\n");
    printf("       MANAJEMEN DETERJEN\n");
    printf("=================================\n");
    printf("Sisa Stok Saat Ini : %.2f gram\n", *stok);
    printf("Takaran Pemakaian  : %.2f gram/kg\n", TAKARAN_DETERJEN_PER_KG);
    printf("---------------------------------\n");
    printf("1. Tambah Stok Deterjen\n");
    printf("2. Kembali ke Menu Utama\n");
    printf("---------------------------------\n");
    printf("Pilih menu [1-2]: ");
    if (scanf("%d", &pilih) != 1) {
        pilih = 0;
    }
    while ((ch = getchar()) != '\n' && ch != EOF);

    if (pilih == 1) {
        printf("Masukkan jumlah tambah stok (gram): ");
        if (scanf("%f", &tambah) != 1) {
            tambah = 0.0f;
        }
        while ((ch = getchar()) != '\n' && ch != EOF);

        if (tambahStokDeterjen(stok, tambah)) {
            simpanStokDeterjen(*stok, &sukses);
            if (sukses) {
                printf("Stok berhasil ditambah! Sisa stok: %.2f gram\n", *stok);
            } else {
                printf("Error: Gagal menyimpan file!\n");
            }
        } else {
            printf("Error: Jumlah tambah stok harus lebih besar dari 0!\n");
        }
    }
}
void simpanStokDeterjen(float stok, int *berhasil) {
    FILE *fp = fopen(NAMA_FILE_DETERJEN, "w");
    if (fp == NULL) {
        *berhasil = 0;
        return;
    }
    fprintf(fp, "%.2f\n", stok);
    fclose(fp);
    *berhasil = 1;
}

float hitungKebutuhanDeterjen(float berat) {
    return berat * TAKARAN_DETERJEN_PER_KG;
}

int tambahStokDeterjen(float *stok, float jumlah) {
    if (jumlah <= 0.0f) {
        return 0;
    }
    *stok += jumlah;
    return 1;
}

int kurangiStokDeterjen(float *stok, float kebutuhan) {
    if (*stok < kebutuhan) {
        return 0;
    }
    *stok -= kebutuhan;
    return 1;
}

void kelolaDeterjen(float *stok) {
    int pilih = 0;
    int sukses = 0;
    float tambah = 0.0f;
    int ch;

    printf("\n=== MANAJEMEN DETERJEN ===\n");
    printf("Sisa stok  : %.2f gram\n", *stok);
    printf("Takaran/kg : %.2f gram\n", TAKARAN_DETERJEN_PER_KG);
    printf("1. Tambah Stok | 2. Kembali\n");
    printf("Pilih [1-2]: ");
    if (scanf("%d", &pilih) != 1) {
        pilih = 0;
    }
    while ((ch = getchar()) != '\n' && ch != EOF);

    if (pilih == 1) {
        printf("Masukkan jumlah tambah stok (gram): ");
        if (scanf("%f", &tambah) != 1) {
            tambah = 0.0f;
        }
        while ((ch = getchar()) != '\n' && ch != EOF);

        if (tambahStokDeterjen(stok, tambah)) {
            simpanStokDeterjen(*stok, &sukses);
            if (sukses) {
                printf("Stok berhasil ditambah! Sisa stok: %.2f gram\n", *stok);
            } else {
                printf("Error: Gagal menyimpan file!\n");
            }
        } else {
            printf("Error: Jumlah harus lebih besar dari 0!\n");
        }
    }
}
