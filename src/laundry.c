#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BATAS_BERAT_DISKON 5.0f
#define TAKARAN_DETERJEN_PER_KG 20.0f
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
int ambilTarif(int kodeLayanan);
int hitungBiayaAkhir(float berat, int tarif);
void inputTransaksi(Transaksi data[], int *n, float *stokDeterjen);
void normalisasiInputID(char input[], char idHasil[]);
int cariIndeksByID(Transaksi data[], int n, char idTarget[]);
void tandaiCucianSelesai(Transaksi *t);
void cetakTransaksiByStatus(Transaksi data[], int n, char statusTarget[]);
void kelolaCeklisSelesai(Transaksi data[], int *n);
void tampilkanHeaderTabel(char judul[]);

//modul pic 2
float hitungTotalBerat(Transaksi data[], int n);
int hitungTransaksiDiskon(Transaksi data[], int n);
int hitungTotalPendapatan(Transaksi data[], int n);
void cetakRekapitulasi(Transaksi data[], int n);
void muatStokDeterjen(float *stok);
void simpanStokDeterjen(float stok, int *berhasil);
float hitungKebutuhanDeterjen(float berat);
int tambahStokDeterjen(float *stok, float jumlah);
int kurangiStokDeterjen(float *stok, float kebutuhan);
void bersihkanBufferInput(void);
void tampilkanMenuDeterjen(float stok);
int bacaPilihanMenuDeterjen(void);
float bacaJumlahTambahStok(void);
void prosesTambahStok(float *stok);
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

int ambilTarif(int kodeLayanan) {
    if (kodeLayanan == 1) {
        return TARIF_CUCI_KERING;
    } else if (kodeLayanan == 2) {
        return TARIF_CUCI_SETRIKA;
    } else if (kodeLayanan == 3) {
        return TARIF_EXPRESS;
    } else {
        return 0;
    }
}

int hitungBiayaAkhir(float berat, int tarif) {
    float biayaAwal = berat * tarif;
    float total;

    if (berat > BATAS_BERAT_DISKON) {
        total = biayaAwal - (biayaAwal * PERSEN_DISKON / 100.0f);
    } else {
        total = biayaAwal;
    }

    return (int)(total + 0.5f);
}

void inputTransaksi(Transaksi data[], int *n, float *stokDeterjen) {
    Transaksi baru;
    int kodeLayanan = 0;
    int tarif;
    int i, len, valid, adaDigit, ch, statusScan;
    int suksesPotong = 0;
    int suksesSimpanData = 0;
    int suksesSimpanStok = 0;
    float butuhDeterjen = 0.0f;

    if (*n >= MAX) {
        printf("Error: Kapasitas data transaksi sudah penuh (%d)!\n", MAX);
        return;
    }

    printf("=============================================================\n");
    printf("                  INPUT TRANSAKSI LAUNDRY\n");
    printf("=============================================================\n");
    printf("Sisa Stok Deterjen   : %.2f gram (%.2f gram/kg)\n",
           *stokDeterjen, TAKARAN_DETERJEN_PER_KG);
    printf("-------------------------------------------------------------\n");

    do {
        printf("Nama Pelanggan       : ");
        if (fgets(baru.nama, sizeof(baru.nama), stdin) == NULL) {
            return;
        }
        if (strchr(baru.nama, '\n') == NULL) {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
        len = (int)strlen(baru.nama);
        while (len > 0 && (baru.nama[len - 1] == '\n' || baru.nama[len - 1] == '\r')) {
            baru.nama[len - 1] = '\0';
            len--;
        }
        valid = 0;
        for (i = 0; baru.nama[i] != '\0'; i++) {
            if (baru.nama[i] == '|') {
                valid = -1;
                break;
            }
            if (baru.nama[i] != ' ' && baru.nama[i] != '\t') {
                valid = 1;
            }
        }
        if (valid <= 0) {
            printf("Error: Nama pelanggan tidak boleh kosong atau mengandung '|'.\n");
        }
    } while (valid <= 0);

    do {
        printf("Nomor Telepon        : ");
        if (fgets(baru.noTelp, sizeof(baru.noTelp), stdin) == NULL) {
            return;
        }
        if (strchr(baru.noTelp, '\n') == NULL) {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
        len = (int)strlen(baru.noTelp);
        while (len > 0 && (baru.noTelp[len - 1] == '\n' || baru.noTelp[len - 1] == '\r')) {
            baru.noTelp[len - 1] = '\0';
            len--;
        }
        valid = 1;
        adaDigit = 0;
        for (i = 0; baru.noTelp[i] != '\0'; i++) {
            char c = baru.noTelp[i];
            if (c >= '0' && c <= '9') {
                adaDigit = 1;
            } else if (c != '+' && c != '-' && c != ' ') {
                valid = 0;
                break;
            }
        }
        if (!valid || !adaDigit) {
            printf("Error: Nomor telepon wajib berisi angka (boleh +, -, spasi) dan tidak boleh kosong.\n");
        }
    } while (!valid || !adaDigit);

    printf("\nDaftar Layanan:\n");
    printf("  1. Cuci Kering   (Rp 5000/kg)\n");
    printf("  2. Cuci Setrika  (Rp 7000/kg)\n");
    printf("  3. Express       (Rp 10000/kg)\n");
    do {
        printf("Pilih Layanan [1-3]  : ");
        statusScan = scanf("%d", &kodeLayanan);
        if (statusScan == EOF) {
            return;
        }
        if (statusScan != 1) {
            kodeLayanan = 0;
        }
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        if (kodeLayanan < 1 || kodeLayanan > 3) {
            printf("Error: Jenis layanan hanya boleh 1, 2, atau 3!\n");
        }
    } while (kodeLayanan < 1 || kodeLayanan > 3);

    if (kodeLayanan == 1) {
        strcpy(baru.jenisLayanan, "Cuci Kering");
    } else if (kodeLayanan == 2) {
        strcpy(baru.jenisLayanan, "Cuci Setrika");
    } else {
        strcpy(baru.jenisLayanan, "Express");
    }

    do {
        printf("Berat Cucian (kg)    : ");
        statusScan = scanf("%f", &baru.berat);
        if (statusScan == EOF) {
            return;
        }
        if (statusScan != 1) {
            baru.berat = 0.0f;
        }
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        if (baru.berat <= 0.0f) {
            printf("Error: Berat cucian harus lebih besar dari 0!\n");
        }
    } while (baru.berat <= 0.0f);

    butuhDeterjen = hitungKebutuhanDeterjen(baru.berat);
    suksesPotong = kurangiStokDeterjen(stokDeterjen, butuhDeterjen);
    if (!suksesPotong) {
        printf("\nError: Stok deterjen tidak mencukupi!\n");
        printf("Kebutuhan : %.2f gram | Sisa stok : %.2f gram\n",
               butuhDeterjen, *stokDeterjen);
        printf("Silakan tambah stok melalui menu Manajemen Deterjen terlebih dahulu.\n");
        return;
    }

    generateID(*n, baru.id);
    tarif = ambilTarif(kodeLayanan);
    baru.totalBiaya = hitungBiayaAkhir(baru.berat, tarif);
    strcpy(baru.status, STATUS_BELUM);

    data[*n] = baru;
    (*n)++;
    simpanDataKeFile(data, *n, &suksesSimpanData);
    simpanStokDeterjen(*stokDeterjen, &suksesSimpanStok);

    printf("\n-------------------------------------------------------------\n");
    if (suksesSimpanData && suksesSimpanStok) {
        printf("Transaksi berhasil disimpan!\n");
    } else {
        printf("Peringatan: Transaksi tercatat di memori, namun gagal menyimpan file.\n");
    }
    printf("ID Transaksi      : %s\n", baru.id);
    printf("Nama              : %s\n", baru.nama);
    printf("No. Telepon       : %s\n", baru.noTelp);
    printf("Layanan           : %s (Rp %d/kg)\n", baru.jenisLayanan, tarif);
    printf("Berat Cucian      : %.2f kg\n", baru.berat);
    if (baru.berat > BATAS_BERAT_DISKON) {
        printf("Keterangan        : Diskon %d%% diterapkan (berat > 5 kg)\n", PERSEN_DISKON);
    }
    printf("Total Biaya       : Rp %d\n", baru.totalBiaya);
    printf("Status            : %s\n", baru.status);
    printf("Deterjen Terpakai : %.2f gram (Sisa stok: %.2f gram)\n",
           butuhDeterjen, *stokDeterjen);
    printf("-------------------------------------------------------------\n");
}

void normalisasiInputID(char input[], char idHasil[]) {
    int start = 0;
    int end = (int)strlen(input) - 1;
    int i;
    int nomor = 0;

    idHasil[0] = '\0';
    while (start <= end && (input[start] == ' ' || input[start] == '\t' ||
                            input[start] == '\r' || input[start] == '\n')) {
        start++;
    }
    while (end >= start && (input[end] == ' ' || input[end] == '\t' ||
                            input[end] == '\r' || input[end] == '\n')) {
        end--;
    }

    if (start > end) {
        return;
    }

    if (input[start] == 'L' || input[start] == 'l') {
        start++;
    }

    if (start > end) {
        return;
    }

    for (i = start; i <= end; i++) {
        if (input[i] < '0' || input[i] > '9') {
            return;
        }
        nomor = nomor * 10 + (input[i] - '0');
        if (nomor > 999) {
            return;
        }
    }

    if (nomor > 0 && nomor <= 999) {
        sprintf(idHasil, "L%03d", nomor);
    }
}

int cariIndeksByID(Transaksi data[], int n, char idTarget[]) {
    int i;

    for (i = 0; i < n; i++) {
        if (strcmp(data[i].id, idTarget) == 0) {
            return i;
        }
    }

    return -1;
}

void tandaiCucianSelesai(Transaksi *t) {
    strcpy((*t).status, STATUS_SELESAI);
}

void cetakTransaksiByStatus(Transaksi data[], int n, char statusTarget[]) {
    int i;
    int ditemukan = 0;
    char judul[64];

    sprintf(judul, "DAFTAR CUCIAN - STATUS: %s", statusTarget);
    tampilkanHeaderTabel(judul);

    for (i = 0; i < n; i++) {
        if (strcmp(data[i].status, statusTarget) == 0) {
            printf("%-5s | %-18s | %-13s | %-12s | %6.2f kg | Rp %-7d | %-12s\n",
                   data[i].id,
                   data[i].nama,
                   data[i].noTelp,
                   data[i].jenisLayanan,
                   data[i].berat,
                   data[i].totalBiaya,
                   data[i].status);
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("Tidak ada cucian dengan status %s.\n", statusTarget);
    }
    printf("===============================================================================================\n");
    printf("Total cucian (%s): %d\n", statusTarget, ditemukan);
}

void kelolaCeklisSelesai(Transaksi data[], int *n) {
    char inputID[20];
    char idTarget[10];
    int i, start, end, idx, ch;
    int jumlahBelum = 0;
    int selesai = 0;
    int suksesSimpan = 0;

    printf("===============================================================================================\n");
    printf("                                 CEKLIS CUCIAN SELESAI\n");
    printf("===============================================================================================\n");

    if (*n == 0) {
        printf("Belum ada data transaksi laundry.\n");
        return;
    }

    for (i = 0; i < *n; i++) {
        if (strcmp(data[i].status, STATUS_BELUM) == 0) {
            jumlahBelum++;
        }
    }

    if (jumlahBelum == 0) {
        printf("Semua cucian sudah berstatus %s.\n", STATUS_SELESAI);
        return;
    }

    cetakTransaksiByStatus(data, *n, STATUS_BELUM);

    do {
        printf("\nMasukkan nomor/ID cucian yang sudah selesai (contoh: 5 atau L005, ketik 0 untuk batal): ");
        if (fgets(inputID, sizeof(inputID), stdin) == NULL) {
            return;
        }
        if (strchr(inputID, '\n') == NULL) {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }

        start = 0;
        end = (int)strlen(inputID) - 1;
        while (start <= end && (inputID[start] == ' ' || inputID[start] == '\t' ||
                                inputID[start] == '\r' || inputID[start] == '\n')) {
            start++;
        }
        while (end >= start && (inputID[end] == ' ' || inputID[end] == '\t' ||
                                inputID[end] == '\r' || inputID[end] == '\n')) {
            end--;
        }

        if (start == end && inputID[start] == '0') {
            printf("Aksi dibatalkan. Kembali ke Menu Utama.\n");
            selesai = 1;
        } else {
            normalisasiInputID(inputID, idTarget);
            if (idTarget[0] == '\0') {
                printf("Error: Format ID tidak valid! Masukkan angka (misal 5) atau kode ID (misal L005).\n");
            } else {
                idx = cariIndeksByID(data, *n, idTarget);
                if (idx == -1) {
                    printf("Error: Transaksi dengan ID %s tidak ditemukan!\n", idTarget);
                } else if (strcmp(data[idx].status, STATUS_SELESAI) == 0) {
                    printf("Info: Transaksi %s (%s) sudah berstatus %s.\n",
                           data[idx].id, data[idx].nama, STATUS_SELESAI);
                } else {
                    tandaiCucianSelesai(&data[idx]);
                    simpanDataKeFile(data, *n, &suksesSimpan);
                    printf("\n-------------------------------------------------------------\n");
                    if (suksesSimpan) {
                        printf("Berhasil! Cucian %s (%s) telah ditandai %s.\n",
                               data[idx].id, data[idx].nama, data[idx].status);
                        printf("Status diperbarui dan berpindah ke Daftar Cucian Selesai.\n");
                    } else {
                        printf("Peringatan: Status berubah di memori, namun gagal menyimpan file %s!\n",
                               NAMA_FILE);
                    }
                    printf("-------------------------------------------------------------\n");
                    selesai = 1;
                }
            }
        }
    } while (!selesai);
}
//Pic 2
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

void bersihkanBufferInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void tampilkanMenuDeterjen(float stok) {
    printf("=================================\n");
    printf("       MANAJEMEN DETERJEN\n");
    printf("=================================\n");
    printf("Sisa Stok Saat Ini : %.2f gram\n", stok);
    printf("Takaran Pemakaian  : %.2f gram/kg\n", TAKARAN_DETERJEN_PER_KG);
    printf("---------------------------------\n");
    printf("1. Tambah Stok Deterjen\n");
    printf("2. Kembali ke Menu Utama\n");
    printf("---------------------------------\n");
}

int bacaPilihanMenuDeterjen(void) {
    int pilih = 0;
    printf("Pilih menu [1-2]: ");
    if (scanf("%d", &pilih) != 1) {
        pilih = 0;
    }
    bersihkanBufferInput();
    return pilih;
}

// 4. Tugas tunggal: membaca input jumlah tambah stok (float)
float bacaJumlahTambahStok(void) {
    float tambah = 0.0f;
    printf("Masukkan jumlah tambah stok (gram): ");
    if (scanf("%f", &tambah) != 1) {
        tambah = 0.0f;
    }
    bersihkanBufferInput();
    return tambah;
}

void prosesTambahStok(float *stok) {
    float tambah = bacaJumlahTambahStok();
    int sukses = 0;

    if (!tambahStokDeterjen(stok, tambah)) {
        printf("Error: Jumlah tambah stok harus lebih besar dari 0!\n");
        return;
    }

    simpanStokDeterjen(*stok, &sukses);
    if (sukses) {
        printf("Stok berhasil ditambah! Sisa stok: %.2f gram\n", *stok);
    } else {
        printf("Error: Gagal menyimpan file!\n");
    }
}

void kelolaDeterjen(float *stok) {
    int pilih;
    tampilkanMenuDeterjen(*stok);
    pilih = bacaPilihanMenuDeterjen();

    if (pilih == 1) {
        prosesTambahStok(stok);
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
