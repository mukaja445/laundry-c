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
printf("=\n");
printf("       MANAJEMEN DETERJEN\n");
printf("=\n");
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

/* ============================================================================

File      : laundry_aqeel.c

Program   : Aplikasi Laundry (Bagian Modul PIC: Aqeel - v3.0 Strictly Modular)

Deskripsi : Arsitektur Strictly Modular 3 Lapis:

        - Lapis 1 (Pure Core / Tanpa I/O & Tanpa Mutasi State)


          1. validasiStringDasar()  [Helper internal static]


          2. validasiNama()


          3. validasiNoTelp()


          4. validasiLayanan()


          5. validasiBerat()


          6. konversiNamaLayanan()


          7. generateIdTransaksi()


          8. buatRecordTransaksi()


        - Lapis 2 (Transaction Processing / Pure Business Logic)


          9. prosesTambahTransaksi() [Tidak memodifikasi array data[]]


        - Lapis 3 (Application & Thin I/O Shell)


         10. bacaStringAman()        [Helper internal static]


         11. bacaIntegerAman()       [Helper internal static]


         12. inputDataTransaksi()    [Helper internal static]


         13. tampilkanRingkasanTransaksi() [Helper internal static]


         14. tambahTransaksi()       [Koordinator utama]


Author    : Aqeel Rehansage Muhammad Farhan (261524003)

Tim       : Tim A2 - JTK Polban

Tgl/Versi : 2026-12-22 / v3.0 (Audit-Compliant Strictly Modular)

============================================================================ */

#include <stdbool.h>

#define KODE_CUCI_KERING 1
#define KODE_CUCI_SETRIKA 2
#define KODE_EXPRESS 3

typedef bool boolean;

typedef enum {
STATUS_SUKSES = 0,
STATUS_PENUH,
STATUS_NAMA_INVALID,
STATUS_TELP_INVALID,
STATUS_LAYANAN_INVALID,
STATUS_BERAT_INVALID
} StatusTransaksi;

/* ============================================================================

PROTOTIPE MODUL PUBLIK (PIC: AQEEL)

============================================================================ */
boolean validasiNama(const char nama[]);
boolean validasiNoTelp(const char noTelp[]);
boolean validasiLayanan(int kodeLayanan);
boolean validasiBerat(int berat);
const char *konversiNamaLayanan(int kodeLayanan);
boolean generateIdTransaksi(int nomorUrut, char idOut[], size_t ukuranBuffer);
Transaksi buatRecordTransaksi(const char id[], const char nama[],
const char noTelp[], const char layanan[],
int berat, long totalBiaya);
StatusTransaksi prosesTambahTransaksi(int nomorUrut,
const char nama[], const char noTelp[],
int kodeLayanan, int berat,
long *diskonOut, Transaksi *hasilOut);
void tambahTransaksi(Transaksi data[], int *jumlah, char namaFile[]);

/* ============================================================================

PROTOTIPE HELPER INTERNAL (STATIC / TERENKAPSULASI)

============================================================================ */
static boolean validasiStringDasar(const char teks[]);
static boolean bacaStringAman(const char prompt[], char buffer[], size_t ukuran);
static boolean bacaIntegerAman(const char prompt[], int *nilaiOut);
static boolean inputDataTransaksi(char nama[], size_t szNama,
char noTelp[], size_t szTelp,
int *kodeLayananOut, int *beratOut);
static void tampilkanRingkasanTransaksi(const Transaksi *hasil, long diskon);

/* ============================================================================

IMPLEMENTASI LAPIS 1: PURE CORE (BEBAS I/O & BEBAS MUTASI GLOBAL)

============================================================================ */

/* =======================================================

MODUL     : validasiStringDasar()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Helper internal untuk memeriksa agar string tidak

        NULL, tidak kosong, ada non-whitespace, dan tanpa '|'.


INPUT     : teks[] (const char yang diperiksa).

OUTPUT    : true jika memenuhi syarat; false jika tidak.

======================================================= */
static boolean validasiStringDasar(const char teks[]) {
size_t i;
boolean adaKarakterValid = false;

if (teks == NULL || teks[0] == '\0') {
return false;
}

for (i = 0; teks[i] != '\0'; i++) {
if (teks[i] == '|') {
return false;
}
if (teks[i] != ' ' && teks[i] != '\t' &&
teks[i] != '\n' && teks[i] != '\r') {
adaKarakterValid = true;
}
}

return adaKarakterValid;
}

/* =======================================================

MODUL     : validasiNama()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Memeriksa keabsahan input nama pelanggan.

INPUT     : nama[] (const char, tidak dimodifikasi).

OUTPUT    : true jika valid; false jika tidak valid.

======================================================= */
boolean validasiNama(const char nama[]) {
return validasiStringDasar(nama);
}

/* =======================================================

MODUL     : validasiNoTelp()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Memeriksa keabsahan nomor telepon pelanggan.

INPUT     : noTelp[] (const char, tidak dimodifikasi).

OUTPUT    : true jika valid; false jika tidak valid.

======================================================= */
boolean validasiNoTelp(const char noTelp[]) {
return validasiStringDasar(noTelp);
}

/* =======================================================

MODUL     : validasiLayanan()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Memeriksa keabsahan pilihan kode layanan.

INPUT     : kodeLayanan (bilangan bulat pilihan layanan).

OUTPUT    : true jika bernilai 1, 2, atau 3; false lainnya.

======================================================= */
boolean validasiLayanan(int kodeLayanan) {
return (kodeLayanan == KODE_CUCI_KERING ||
kodeLayanan == KODE_CUCI_SETRIKA ||
kodeLayanan == KODE_EXPRESS) ? true : false;
}

/* =======================================================

MODUL     : validasiBerat()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Memeriksa keabsahan input berat cucian (kg).

INPUT     : berat (bilangan bulat berat cucian dalam kg).

OUTPUT    : true jika berat > 0; false jika berat <= 0.

======================================================= */
boolean validasiBerat(int berat) {
return (berat > 0) ? true : false;
}

/* =======================================================

MODUL     : konversiNamaLayanan()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Mengonversi kode layanan menjadi string literal.

INPUT     : kodeLayanan (1, 2, atau 3).

OUTPUT    : Nama layanan read-only atau "Tidak Diketahui".

======================================================= */
const char *konversiNamaLayanan(int kodeLayanan) {
if (kodeLayanan == KODE_CUCI_KERING) {
return "Cuci Kering";
} else if (kodeLayanan == KODE_CUCI_SETRIKA) {
return "Cuci Setrika";
} else if (kodeLayanan == KODE_EXPRESS) {
return "Express";
}
return "Tidak Diketahui";
}

/* =======================================================

MODUL     : generateIdTransaksi()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Membentuk ID transaksi unik berurutan berformat Lxxx.

I.S.      : nomorUrut terdefinisi (>= 1); isi idOut[] sembarang.

F.S.      : idOut[] terisi string ID berformat "L" diikuti 3 digit

        angka berawal nol (misal "L001", "L005").


======================================================= */
boolean generateIdTransaksi(int nomorUrut, char idOut[], size_t ukuranBuffer) {
int written;

if (idOut == NULL || ukuranBuffer == 0 || nomorUrut < 1) {
return false;
}

written = snprintf(idOut, ukuranBuffer, "L%03d", nomorUrut);
return (written > 0 && (size_t)written < ukuranBuffer) ? true : false;
}

/* =======================================================

MODUL     : buatRecordTransaksi()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Membentuk dan mengembalikan record Transaksi baru.

INPUT     : id[], nama[], noTelp[], layanan[], berat, totalBiaya.

OUTPUT    : Nilai struct Transaksi yang terisi dengan aman.

======================================================= */
Transaksi buatRecordTransaksi(const char id[], const char nama[],
const char noTelp[], const char layanan[],
int berat, long totalBiaya) {
Transaksi rec;

memset(&rec, 0, sizeof(rec));
snprintf(rec.id, sizeof(rec.id), "%s", (id != NULL) ? id : "");
snprintf(rec.nama, sizeof(rec.nama), "%s", (nama != NULL) ? nama : "");
snprintf(rec.noTelp, sizeof(rec.noTelp), "%s", (noTelp != NULL) ? noTelp : "");
snprintf(rec.jenisLayanan, sizeof(rec.jenisLayanan), "%s", (layanan != NULL) ? layanan : "");
rec.berat = (float)berat;
rec.totalBiaya = (int)totalBiaya;
snprintf(rec.status, sizeof(rec.status), "%s", STATUS_BELUM);

return rec;
}

/* ============================================================================

IMPLEMENTASI LAPIS 2: TRANSACTION PROCESSING (PURE BUSINESS LOGIC)

============================================================================ */

/* =======================================================

MODUL     : prosesTambahTransaksi()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Memvalidasi input, menghitung biaya melalui fungsi

        yang tersedia, dan membentuk record Transaksi baru TANPA


        memodifikasi array data[] maupun jumlah.


I.S.      : nomorUrut dan seluruh parameter input terdefinisi.

F.S.      : *diskonOut dan *hasilOut terisi bila STATUS_SUKSES.

======================================================= */
StatusTransaksi prosesTambahTransaksi(int nomorUrut,
const char nama[], const char noTelp[],
int kodeLayanan, int berat,
long *diskonOut, Transaksi *hasilOut) {
char id[10];
const char *layanan;
int tarif;
long biayaAwal;
long diskon = 0L;
long totalBiaya;
Transaksi recordBaru;

if (hasilOut == NULL || nomorUrut < 1 || nomorUrut > MAX) {
return STATUS_PENUH;
}
if (validasiNama(nama) == false) {
return STATUS_NAMA_INVALID;
}
if (validasiNoTelp(noTelp) == false) {
return STATUS_TELP_INVALID;
}
if (validasiLayanan(kodeLayanan) == false) {
return STATUS_LAYANAN_INVALID;
}
if (validasiBerat(berat) == false) {
return STATUS_BERAT_INVALID;
}

generateIdTransaksi(nomorUrut, id, sizeof(id));
layanan = konversiNamaLayanan(kodeLayanan);
tarif = ambilTarif(kodeLayanan);
biayaAwal = (long)berat * (long)tarif;
totalBiaya = (long)hitungBiayaAkhir((float)berat, tarif);
if ((float)berat > BATAS_BERAT_DISKON) {
diskon = biayaAwal - totalBiaya;
}

recordBaru = buatRecordTransaksi(id, nama, noTelp, layanan, berat, totalBiaya);

if (diskonOut != NULL) {
*diskonOut = diskon;
}
*hasilOut = recordBaru;

return STATUS_SUKSES;
}

/* ============================================================================

IMPLEMENTASI LAPIS 3: APPLICATION & THIN I/O SHELL

============================================================================ */

/* =======================================================

MODUL     : bacaStringAman()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Membaca satu baris string dari stdin secara aman

        dan menghapus karakter newline ('\n' / '\r').


I.S.      : prompt[] dan ukuran buffer terdefinisi.

F.S.      : buffer[] berisi string bersih; false jika EOF.

======================================================= */
static boolean bacaStringAman(const char prompt[], char buffer[], size_t ukuran) {
size_t len;

printf("%s", prompt);
if (fgets(buffer, (int)ukuran, stdin) == NULL) {
return false;
}

len = strlen(buffer);
if (len > 0 && buffer[len - 1] == '\n') {
buffer[len - 1] = '\0';
len--;
} else {
bersihkanBufferInput();
}
if (len > 0 && buffer[len - 1] == '\r') {
buffer[len - 1] = '\0';
}

return true;
}

/* =======================================================

MODUL     : bacaIntegerAman()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Membaca satu bilangan bulat dari stdin dan

        membersihkan sisa karakter di buffer.


I.S.      : prompt[] terdefinisi; nilaiOut menunjuk ke int.

F.S.      : *nilaiOut terisi angka (atau -1 bila gagal parse);

        mengembalikan false jika EOF.


======================================================= */
static boolean bacaIntegerAman(const char prompt[], int *nilaiOut) {
int statusScan;

printf("%s", prompt);
statusScan = scanf("%d", nilaiOut);
if (statusScan == EOF) {
return false;
}
if (statusScan != 1) {
*nilaiOut = -1;
}
bersihkanBufferInput();

return true;
}

/* =======================================================

MODUL     : inputDataTransaksi()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Mengumpulkan dan memvalidasi seluruh input

        interaktif dari pengguna untuk 1 transaksi.


I.S.      : Buffer output dan ukuran masing-masing terdefinisi.

F.S.      : Seluruh parameter output terisi data valid;

        mengembalikan false jika input dibatalkan (EOF).


======================================================= */
static boolean inputDataTransaksi(char nama[], size_t szNama,
char noTelp[], size_t szTelp,
int *kodeLayananOut, int *beratOut) {
printf("\n--- INPUT TRANSAKSI BARU ---\n");

do {
if (bacaStringAman("Nama Pelanggan       : ", nama, szNama) == false) {
return false;
}
if (validasiNama(nama) == false) {
printf("Error: Nama pelanggan tidak boleh kosong atau mengandung '|'. Silakan ulangi.\n");
}
} while (validasiNama(nama) == false);

do {
if (bacaStringAman("Nomor Telepon        : ", noTelp, szTelp) == false) {
return false;
}
if (validasiNoTelp(noTelp) == false) {
printf("Error: Nomor telepon tidak boleh kosong atau mengandung '|'. Silakan ulangi.\n");
}
} while (validasiNoTelp(noTelp) == false);

do {
if (bacaIntegerAman("Jenis Layanan (1: Cuci Kering, 2: Cuci Setrika, 3: Express): ",
kodeLayananOut) == false) {
return false;
}
if (validasiLayanan(*kodeLayananOut) == false) {
printf("Error: Pilihan layanan harus 1, 2, atau 3. Silakan ulangi.\n");
}
} while (validasiLayanan(*kodeLayananOut) == false);

do {
if (bacaIntegerAman("Berat Cucian (kg)    : ", beratOut) == false) {
return false;
}
if (validasiBerat(*beratOut) == false) {
printf("Error: Berat cucian harus lebih dari 0 kg. Silakan ulangi.\n");
}
} while (validasiBerat(*beratOut) == false);

return true;
}

/* =======================================================

MODUL     : tampilkanRingkasanTransaksi()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Menampilkan ringkasan transaksi yang berhasil dicatat.

I.S.      : hasil dan diskon terdefinisi.

F.S.      : Ringkasan transaksi tampil rapi di layar.

======================================================= */
static void tampilkanRingkasanTransaksi(const Transaksi *hasil, long diskon) {
printf("\nTransaksi berhasil dicatat!\n");
printf("ID: %s | Layanan: %s | Berat: %.2f kg | Total Biaya: Rp %d",
hasil->id, hasil->jenisLayanan, hasil->berat, hasil->totalBiaya);
if (diskon > 0L) {
printf(" (Diskon %d%% diterapkan)", PERSEN_DISKON);
}
printf("\n");
}

/* =======================================================

MODUL     : tambahTransaksi()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Koordinator tipis: cek kapasitas -> input -> proses

        bisnis -> simpan array -> simpan file -> ringkasan.


I.S.      : data[0..*jumlah-1] berisi transaksi yang sudah ada.

F.S.      : Jika kapasitas belum penuh dan valid, 1 transaksi baru

        ditambahkan ke data[*jumlah], *jumlah bertambah 1,


        dan seluruh data disimpan ke namaFile[].


======================================================= */
void tambahTransaksi(Transaksi data[], int *jumlah, char namaFile[]) {
char nama[50];
char noTelp[20];
int kodeLayanan = -1;
int berat = -1;
long diskon = 0L;
int berhasilSimpan = 0;
Transaksi hasil;
StatusTransaksi status;

(void)namaFile;

if (*jumlah >= MAX) {
printf("Kapasitas data transaksi penuh (maksimal %d transaksi).\n", MAX);
return;
}

if (inputDataTransaksi(nama, sizeof(nama), noTelp, sizeof(noTelp),
&kodeLayanan, &berat) == false) {
printf("\nInput dibatalkan.\n");
return;
}

status = prosesTambahTransaksi(*jumlah + 1, nama, noTelp,
kodeLayanan, berat, &diskon, &hasil);
if (status != STATUS_SUKSES) {
printf("Error: Gagal memproses transaksi (kode status: %d).\n", (int)status);
return;
}

data[*jumlah] = hasil;
(*jumlah)++;

simpanDataKeFile(data, *jumlah, &berhasilSimpan);
tampilkanRingkasanTransaksi(&hasil, diskon);
}
