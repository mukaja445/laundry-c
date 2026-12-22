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

/* =========================================================================
- PROTOTIPE MODUL BAGIAN 1 - PIC 1: Fajri Judika Aditya (261524011)
- ========================================================================= */
#define BATAS_BERAT_MAKS 1000.0f

/* --- Helper Internal PIC 1 (static) --- */
static void bacaBarisInput(char buf[], int ukuran, int *statusEOF);
static int ekstrakKolom(const char baris[], int *pos, char hasil[], int ukuran);
static int validasiNamaPelanggan(const char nama[]);
static int validasiNoTelepon(const char noTelp[]);
static int cariNomorIDTerbesar(Transaksi data[], int n);
static void inputNamaPelanggan(char nama[], int ukuran, int *batalEOF);
static void inputNoTelepon(char noTelp[], int ukuran, int *batalEOF);
static void inputKodeLayanan(int *kodeLayanan, int *batalEOF);
static void inputBeratCucian(float *berat, int *batalEOF);
static void cetakStrukTransaksi(const Transaksi *t, int tarif,
                                float butuhDeterjen, float sisaStok,
                                int suksesSimpan);

/* ========================================================================
- MODUL       : muatDataDariFile()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Membaca seluruh data transaksi dari data_laundry.txt ke array.
-               Mendukung format 7 kolom, backward compatibility 6 kolom,
-               serta kolom kosong (||). Membuat file otomatis jika belum ada.
- I.S.        : data[] belum terisi, *n sembarang.
- F.S.        : data[0..*n-1] terisi transaksi valid dari file, *n berisi
-               jumlah transaksi yang berhasil dimuat.
- ======================================================================== */
void muatDataDariFile(Transaksi data[], int *n);

/* ========================================================================
- MODUL       : simpanDataKeFile()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Menyimpan seluruh data transaksi dari array ke data_laundry.txt.
- I.S.        : data[0..n-1] terdefinisi, *berhasil sembarang.
- F.S.        : File data_laundry.txt tertulis ulang; *berhasil = 1 jika
-               berhasil atau 0 jika gagal membuka file.
- ======================================================================== */
void simpanDataKeFile(Transaksi data[], int n, int *berhasil);

/* ========================================================================
- MODUL       : generateID()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Membentuk string ID transaksi baru berformat L001, L002, dst.
- I.S.        : n >= 0 terdefinisi, idBaru[] sembarang.
- F.S.        : idBaru[] berisi string "L%03d" berdasarkan n + 1.
- ======================================================================== */
void generateID(int n, char idBaru[]);

/* ========================================================================
- MODUL       : ambilTarif()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Mengembalikan tarif per kg berdasarkan kode layanan.
- INPUT       : kodeLayanan (1=Cuci Kering, 2=Cuci Setrika, 3=Express).
- OUTPUT      : Tarif per kg (int), atau 0 jika kode tidak valid.
- ======================================================================== */
int ambilTarif(int kodeLayanan);

/* ========================================================================
- MODUL       : hitungBiayaAkhir()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Menghitung total biaya laundry termasuk diskon 10% jika
-               berat > 5 kg dengan pembulatan ke bilangan bulat terdekat.
- INPUT       : berat (float > 0), tarif (int > 0).
- OUTPUT      : Total biaya akhir (int), atau 0 jika input tidak valid.
- ======================================================================== */
int hitungBiayaAkhir(float berat, int tarif);

/* ========================================================================
- MODUL       : inputTransaksi()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Prosedur koordinator pencatatan transaksi baru, validasi
-               input, pemotongan stok deterjen, penyimpanan file, rollback
-               bila gagal simpan, dan cetak struk transaksi.
- I.S.        : data[0..*n-1], *n, dan *stokDeterjen terdefinisi.
- F.S.        : Jika valid dan simpan berhasil, transaksi baru ditambahkan
-               ke data[], *n bertambah 1, *stokDeterjen berkurang, dan
-               kedua file diperbarui. Jika gagal/batal, state tetap konsisten.
- ======================================================================== */
void inputTransaksi(Transaksi data[], int *n, float *stokDeterjen);

/* ========================================================================
- MODUL       : normalisasiInputID()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Menormalisasi input nomor/ID (misal "5" atau "l005") menjadi
-               format standar "L005".
- I.S.        : input[] terdefinisi, idHasil[] sembarang.
- F.S.        : idHasil[] berisi "L%03d" jika valid, atau "" jika tidak valid.
- ======================================================================== */
void normalisasiInputID(char input[], char idHasil[]);

/* ========================================================================
- MODUL       : cariIndeksByID()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Mencari indeks transaksi pada array berdasarkan ID target.
- INPUT       : data[], n (jumlah data), idTarget[] (string ID).
- OUTPUT      : Indeks (0..n-1) jika ditemukan, atau -1 jika tidak ditemukan.
- ======================================================================== */
int cariIndeksByID(Transaksi data[], int n, char idTarget[]);

/* ========================================================================
- MODUL       : tandaiCucianSelesai()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Mengubah status satu transaksi menjadi "Selesai".
- I.S.        : (*t).status terdefinisi.
- F.S.        : (*t).status bernilai STATUS_SELESAI ("Selesai").
- ======================================================================== */
void tandaiCucianSelesai(Transaksi *t);

/* ========================================================================
- MODUL       : cetakTransaksiByStatus()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Menampilkan daftar transaksi yang cocok dengan statusTarget.
- I.S.        : data[0..n-1] dan statusTarget[] terdefinisi.
- F.S.        : Tabel transaksi berstatus statusTarget ditampilkan ke stdout.
- ======================================================================== */
void cetakTransaksiByStatus(Transaksi data[], int n, char statusTarget[]);

/* ========================================================================
- MODUL       : kelolaCeklisSelesai()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Mengelola alur penandaan cucian yang sudah selesai via ID
-               dan menyimpannya ke data_laundry.txt.
- I.S.        : data[0..*n-1] dan *n terdefinisi.
- F.S.        : Transaksi terpilih berstatus "Selesai" di memori dan file,
-               atau batal bila pengguna mengetik 0 / mencapai EOF.
- ======================================================================== */
void kelolaCeklisSelesai(Transaksi data[], int *n);
void tampilkanHeaderTabel(char judul[]);

// Modul PIC 2 - Muhamad Azka Fathul Azis (261524018)
/*
- MODUL     : hitungTotalBerat()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menjumlahkan berat cucian dari seluruh transaksi.
- INPUT     : data[] (array Transaksi), n (integer, jumlah transaksi).
- OUTPUT    : total berat seluruh cucian dalam kg (float; 0.0 jika n = 0).
 */
float hitungTotalBerat(Transaksi data[], int n);

/*
- MODUL     : hitungTransaksiDiskon()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menghitung jumlah transaksi dengan berat di atas batas diskon (> 5.0 kg).
- INPUT     : data[] (array Transaksi), n (integer, jumlah transaksi).
- OUTPUT    : jumlah transaksi yang mendapat diskon (integer; 0 jika n = 0).
 */
int hitungTransaksiDiskon(Transaksi data[], int n);

/*
- MODUL     : hitungTotalPendapatan()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menjumlahkan total biaya dari seluruh transaksi yang tersimpan.
- INPUT     : data[] (array Transaksi), n (integer, jumlah transaksi).
- OUTPUT    : total pendapatan seluruh transaksi dalam rupiah (integer; 0 jika n = 0).
 */
int hitungTotalPendapatan(Transaksi data[], int n);

/*
- MODUL     : cetakRekapitulasi()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menampilkan ringkasan transaksi (jumlah, total berat, transaksi diskon, pendapatan).
- I.S.      : data[] berisi n transaksi yang siap direkap.
- F.S.      : Ringkasan 4 metrik rekapitulasi tercetak ke layar tanpa mengubah data.
 */
void cetakRekapitulasi(Transaksi data[], int n);

/*
- MODUL     : muatStokDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Membaca sisa stok deterjen dari file stok_deterjen.txt saat program dimulai.
- I.S.      : Nilai *stok belum dimuat dari file.
- F.S.      : *stok berisi nilai valid dari file; jika file belum ada atau isinya tidak valid,
-             *stok diset 0.00 dan file dibuat jika belum ada.
 */
void muatStokDeterjen(float *stok);

/*
- MODUL     : simpanStokDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menyimpan sisa stok deterjen saat ini ke file stok_deterjen.txt.
- I.S.      : Nilai stok sudah diketahui; status *berhasil belum ditentukan.
- F.S.      : Jika file berhasil dibuka, stok tertulis ke file dan *berhasil = 1;
-             jika gagal membuka file, *berhasil = 0.
 */
void simpanStokDeterjen(float stok, int *berhasil);

/*
- MODUL     : hitungKebutuhanDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menghitung kebutuhan deterjen berdasarkan berat cucian (20.0 gram/kg).
- INPUT     : berat (float, berat cucian dalam kg).
- OUTPUT    : jumlah kebutuhan deterjen dalam gram (float).
 */
float hitungKebutuhanDeterjen(float berat);

/*
- MODUL     : tambahStokDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menambahkan stok deterjen jika jumlah yang dimasukkan lebih dari 0.
- I.S.      : *stok berisi stok saat ini; jumlah adalah nilai tambahan; *berhasil belum terdefinisi.
- F.S.      : Jika jumlah > 0, *stok bertambah sebesar jumlah dan *berhasil = 1;
-             jika jumlah <= 0, *stok tidak berubah dan *berhasil = 0.
 */
void tambahStokDeterjen(float *stok, float jumlah, int *berhasil);

/*
- MODUL     : kurangiStokDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Mengurangi stok deterjen jika stok mencukupi untuk kebutuhan cucian.
- I.S.      : *stok berisi stok saat ini; kebutuhan adalah gram yang dibutuhkan; *berhasil belum terdefinisi.
- F.S.      : Jika *stok >= kebutuhan, *stok berkurang sebesar kebutuhan dan *berhasil = 1;
-             jika *stok < kebutuhan, *stok tidak berubah dan *berhasil = 0.
 */
void kurangiStokDeterjen(float *stok, float kebutuhan, int *berhasil);

/*
- MODUL     : bersihkanBufferInput()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Membersihkan sisa karakter di buffer stdin sampai newline atau EOF.
- I.S.      : Mungkin terdapat sisa karakter di stdin setelah pembacaan scanf.
- F.S.      : Buffer stdin bersih sehingga pembacaan input berikutnya tidak terganggu.
 */
void bersihkanBufferInput(void);

/*
- MODUL     : tampilkanMenuDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menampilkan sisa stok deterjen saat ini, takaran pemakaian, dan opsi submenu.
- I.S.      : Menu manajemen deterjen belum tampil di layar.
- F.S.      : Sisa stok, takaran pemakaian, dan 2 opsi submenu tercetak ke layar.
 */
void tampilkanMenuDeterjen(float stok);

/*
- MODUL     : bacaPilihanMenuDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Membaca pilihan submenu manajemen deterjen dari pengguna dan membersihkan buffer.
- I.S.      : *pilihan belum berisi input terbaru dari pengguna.
- F.S.      : *pilihan berisi angka pilihan pengguna, atau 0 jika input bukan angka; buffer stdin bersih.
 */
void bacaPilihanMenuDeterjen(int *pilihan);

/*
- MODUL     : bacaJumlahTambahStok()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Membaca jumlah gram deterjen yang ingin ditambahkan dari pengguna.
- I.S.      : *jumlah belum berisi input terbaru dari pengguna.
- F.S.      : *jumlah berisi angka desimal gram dari pengguna, atau 0.0 jika input bukan angka; buffer stdin bersih.
 */
void bacaJumlahTambahStok(float *jumlah);

/*
- MODUL     : prosesTambahStok()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Meminta input tambah stok berulang sampai valid (> 0), lalu menyimpan ke file.
- I.S.      : *stok berisi nilai stok deterjen saat ini.
- F.S.      : Input diulang sampai > 0; setelah valid, *stok bertambah dan disimpan ke
-             stok_deterjen.txt disertai pesan status berhasil/gagal.
 */
void prosesTambahStok(float *stok);

/*
- MODUL     : kelolaDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Mengatur perulangan submenu manajemen deterjen sampai user memilih 2 (Kembali).
- I.S.      : *stok berisi nilai stok deterjen saat ini.
- F.S.      : Pilihan tidak valid memicu pesan error dan mengulang menu; perubahan stok
-             tersimpan di *stok dan file sebelum kembali ke Menu Utama.
 */
void kelolaDeterjen(float *stok);

// Modul PIC 3 (Aqeel) - fungsi yang digunakan oleh main()
void clearScreen(void);
void jedaLayar(void);
void tampilkanMenuUtama(void);
void kelolaMenuCetak(Transaksi data[], int n);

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
        printf("Pilih menu [1-5]: ");
        statusScan = scanf("%d", &pilihan);

        if (statusScan == EOF) {
            pilihan = 5;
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
                kelolaCeklisSelesai(data, &jumlahData);
                jedaLayar();
            } else if (pilihan == 4) {
                clearScreen();
                kelolaDeterjen(&stokDeterjen);
                jedaLayar();
            } else if (pilihan == 5) {
                printf("Terima kasih telah menggunakan Aplikasi Laundry.\n");
            } else {
                printf("Error: Pilihan tidak valid! Masukkan angka 1, 2, 3, 4, atau 5.\n");
                jedaLayar();
            }
        }
    } while (pilihan != 5);

    return 0;
}

/* =========================================================================
- IMPLEMENTASI MODUL BAGIAN 1 - PIC 1: Fajri Judika Aditya (261524011)
- ========================================================================= */

static void bacaBarisInput(char buf[], int ukuran, int *statusEOF) {
    int ch;
    int len;

    *statusEOF = 0;
    if (fgets(buf, ukuran, stdin) == NULL) {
        buf[0] = '\0';
        *statusEOF = 1;
        return;
    }
    if (strchr(buf, '\n') == NULL) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    len = (int)strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
        buf[len - 1] = '\0';
        len--;
    }
}

static int ekstrakKolom(const char baris[], int *pos, char hasil[], int ukuran) {
    int idx = 0;

    if (baris[*pos] == '\0' || baris[*pos] == '\n' || baris[*pos] == '\r') {
        hasil[0] = '\0';
        return 0;
    }

    while (baris[*pos] != '\0' && baris[*pos] != '|' &&
           baris[*pos] != '\n' && baris[*pos] != '\r') {
        if (idx < ukuran - 1) {
            hasil[idx] = baris[*pos];
            idx++;
        }
        (*pos)++;
    }
    hasil[idx] = '\0';

    if (baris[*pos] == '|') {
        (*pos)++;
    }
    return 1;
}

static int validasiNamaPelanggan(const char nama[]) {
    int i;
    int adaKarakter = 0;

    for (i = 0; nama[i] != '\0'; i++) {
        if (nama[i] == '|') {
            return 0;
        }
        if (nama[i] != ' ' && nama[i] != '\t') {
            adaKarakter = 1;
        }
    }
    return adaKarakter;
}

static int validasiNoTelepon(const char noTelp[]) {
    int i;
    int adaDigit = 0;

    for (i = 0; noTelp[i] != '\0'; i++) {
        char c = noTelp[i];
        if (c >= '0' && c <= '9') {
            adaDigit = 1;
        } else if (c != '+' && c != '-' && c != ' ') {
            return 0;
        }
    }
    return adaDigit;
}

static int cariNomorIDTerbesar(Transaksi data[], int n) {
    int i;
    int j;
    int maks = 0;

    for (i = 0; i < n; i++) {
        int nomor = 0;
        int valid = 1;
        int mulai = 0;

        if (data[i].id[0] == 'L' || data[i].id[0] == 'l') {
            mulai = 1;
        }
        if (data[i].id[mulai] == '\0') {
            valid = 0;
        }
        for (j = mulai; valid && data[i].id[j] != '\0'; j++) {
            if (data[i].id[j] >= '0' && data[i].id[j] <= '9') {
                nomor = nomor * 10 + (data[i].id[j] - '0');
            } else {
                valid = 0;
            }
        }
        if (valid && nomor > maks) {
            maks = nomor;
        }
    }
    return maks;
}

static void inputNamaPelanggan(char nama[], int ukuran, int *batalEOF) {
    int valid = 0;

    *batalEOF = 0;
    do {
        printf("Nama Pelanggan       : ");
        bacaBarisInput(nama, ukuran, batalEOF);
        if (*batalEOF) {
            return;
        }
        valid = validasiNamaPelanggan(nama);
        if (!valid) {
            printf("Error: Nama pelanggan tidak boleh kosong atau mengandung '|'.\n");
        }
    } while (!valid);
}

static void inputNoTelepon(char noTelp[], int ukuran, int *batalEOF) {
    int valid = 0;

    *batalEOF = 0;
    do {
        printf("Nomor Telepon        : ");
        bacaBarisInput(noTelp, ukuran, batalEOF);
        if (*batalEOF) {
            return;
        }
        valid = validasiNoTelepon(noTelp);
        if (!valid) {
            printf("Error: Nomor telepon wajib berisi angka (boleh +, -, spasi) dan tidak boleh kosong.\n");
        }
    } while (!valid);
}

static void inputKodeLayanan(int *kodeLayanan, int *batalEOF) {
    char baris[64];
    char sisa;
    int hasilScan;

    *kodeLayanan = 0;
    *batalEOF = 0;
    printf("\nDaftar Layanan:\n");
    printf("  1. Cuci Kering   (Rp %d/kg)\n", TARIF_CUCI_KERING);
    printf("  2. Cuci Setrika  (Rp %d/kg)\n", TARIF_CUCI_SETRIKA);
    printf("  3. Express       (Rp %d/kg)\n", TARIF_EXPRESS);
    do {
        printf("Pilih Layanan [1-3]  : ");
        bacaBarisInput(baris, sizeof(baris), batalEOF);
        if (*batalEOF) {
            return;
        }
        hasilScan = sscanf(baris, "%d %c", kodeLayanan, &sisa);
        if (hasilScan != 1 || *kodeLayanan < 1 || *kodeLayanan > 3) {
            *kodeLayanan = 0;
            printf("Error: Jenis layanan hanya boleh angka 1, 2, atau 3!\n");
        }
    } while (*kodeLayanan < 1 || *kodeLayanan > 3);
}

static void inputBeratCucian(float *berat, int *batalEOF) {
    char baris[64];
    char sisa;
    int hasilScan;
    int valid = 0;

    *berat = 0.0f;
    *batalEOF = 0;
    do {
        printf("Berat Cucian (kg)    : ");
        bacaBarisInput(baris, sizeof(baris), batalEOF);
        if (*batalEOF) {
            return;
        }
        if (strchr(baris, ',') != NULL) {
            printf("Error: Gunakan tanda titik (.) untuk desimal (contoh: 5.5), bukan koma!\n");
        } else {
            hasilScan = sscanf(baris, "%f %c", berat, &sisa);
            if (hasilScan != 1 || !(*berat > 0.0f && *berat <= BATAS_BERAT_MAKS)) {
                *berat = 0.0f;
                printf("Error: Berat cucian harus berupa angka valid (> 0 dan <= %.0f kg)!\n",
                       BATAS_BERAT_MAKS);
            } else {
                valid = 1;
            }
        }
    } while (!valid);
}

static void cetakStrukTransaksi(const Transaksi *t, int tarif,
                                float butuhDeterjen, float sisaStok,
                                int suksesSimpan) {
    printf("\n-------------------------------------------------------------\n");
    if (suksesSimpan) {
        printf("Transaksi berhasil disimpan!\n");
    } else {
        printf("Peringatan: Transaksi gagal disimpan ke file.\n");
    }
    printf("ID Transaksi      : %s\n", (*t).id);
    printf("Nama              : %s\n", (*t).nama);
    printf("No. Telepon       : %s\n", (*t).noTelp);
    printf("Layanan           : %s (Rp %d/kg)\n", (*t).jenisLayanan, tarif);
    printf("Berat Cucian      : %.2f kg\n", (*t).berat);
    if ((*t).berat > BATAS_BERAT_DISKON) {
        printf("Keterangan        : Diskon %d%% diterapkan (berat > 5 kg)\n", PERSEN_DISKON);
    }
    printf("Total Biaya       : Rp %d\n", (*t).totalBiaya);
    printf("Status            : %s\n", (*t).status);
    printf("Deterjen Terpakai : %.2f gram (Sisa stok: %.2f gram)\n",
           butuhDeterjen, sisaStok);
    printf("-------------------------------------------------------------\n");
}

/* ========================================================================
- MODUL       : muatDataDariFile()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Membaca seluruh data transaksi dari data_laundry.txt ke array.
-               Mendukung format 7 kolom, backward compatibility 6 kolom,
-               serta kolom kosong (||). Membuat file otomatis jika belum ada.
- I.S.        : data[] belum terisi, *n sembarang.
- F.S.        : data[0..*n-1] terisi transaksi valid dari file, *n berisi
-               jumlah transaksi yang berhasil dimuat.
- ======================================================================== */
void muatDataDariFile(Transaksi data[], int *n) {
    FILE *fp;
    char baris[256];
    char strBerat[32];
    char strBiaya[32];
    char sisa;
    int pos;
    int adaKolom7;
    float beratTemp;
    int biayaTemp;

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
        pos = 0;
        if (!ekstrakKolom(baris, &pos, data[*n].id, (int)sizeof(data[*n].id))) {
            continue;
        }
        if (data[*n].id[0] == '\0') {
            continue;
        }
        ekstrakKolom(baris, &pos, data[*n].nama, (int)sizeof(data[*n].nama));
        ekstrakKolom(baris, &pos, data[*n].noTelp, (int)sizeof(data[*n].noTelp));
        ekstrakKolom(baris, &pos, data[*n].jenisLayanan, (int)sizeof(data[*n].jenisLayanan));
        ekstrakKolom(baris, &pos, strBerat, (int)sizeof(strBerat));
        ekstrakKolom(baris, &pos, strBiaya, (int)sizeof(strBiaya));
        adaKolom7 = ekstrakKolom(baris, &pos, data[*n].status, (int)sizeof(data[*n].status));

        if (sscanf(strBerat, "%f %c", &beratTemp, &sisa) != 1 ||
            !(beratTemp > 0.0f && beratTemp <= BATAS_BERAT_MAKS)) {
            continue;
        }
        if (sscanf(strBiaya, "%d %c", &biayaTemp, &sisa) != 1 || biayaTemp < 0) {
            continue;
        }
        if (data[*n].nama[0] == '\0' || data[*n].jenisLayanan[0] == '\0') {
            continue;
        }
        if (data[*n].noTelp[0] == '\0') {
            strcpy(data[*n].noTelp, "-");
        }
        data[*n].berat = beratTemp;
        data[*n].totalBiaya = biayaTemp;

        if (!adaKolom7 || data[*n].status[0] == '\0') {
            strcpy(data[*n].status, STATUS_BELUM);
        }
        (*n)++;
    }

    fclose(fp);
}

/* ========================================================================
- MODUL       : simpanDataKeFile()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Menyimpan seluruh data transaksi dari array ke data_laundry.txt.
- I.S.        : data[0..n-1] terdefinisi, *berhasil sembarang.
- F.S.        : File data_laundry.txt tertulis ulang; *berhasil = 1 jika
-               berhasil atau 0 jika gagal membuka file.
- ======================================================================== */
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

/* ========================================================================
- MODUL       : generateID()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Membentuk string ID transaksi baru berformat L001, L002, dst.
- I.S.        : n >= 0 terdefinisi, idBaru[] sembarang.
- F.S.        : idBaru[] berisi string "L%03d" berdasarkan n + 1.
- ======================================================================== */
void generateID(int n, char idBaru[]) {
    sprintf(idBaru, "L%03d", n + 1);
}

/* ========================================================================
- MODUL       : ambilTarif()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Mengembalikan tarif per kg berdasarkan kode layanan.
- INPUT       : kodeLayanan (1=Cuci Kering, 2=Cuci Setrika, 3=Express).
- OUTPUT      : Tarif per kg (int), atau 0 jika kode tidak valid.
- ======================================================================== */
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

/* ========================================================================
- MODUL       : hitungBiayaAkhir()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Menghitung total biaya laundry termasuk diskon 10% jika
-               berat > 5 kg dengan pembulatan ke bilangan bulat terdekat.
- INPUT       : berat (float > 0), tarif (int > 0).
- OUTPUT      : Total biaya akhir (int), atau 0 jika input tidak valid.
- ======================================================================== */
int hitungBiayaAkhir(float berat, int tarif) {
    double biayaAwal;
    double total;

    if (!(berat > 0.0f && berat <= BATAS_BERAT_MAKS) || tarif <= 0) {
        return 0;
    }

    biayaAwal = (double)berat * (double)tarif;
    if (berat > BATAS_BERAT_DISKON) {
        total = biayaAwal - (biayaAwal * (double)PERSEN_DISKON / 100.0);
    } else {
        total = biayaAwal;
    }

    return (int)(total + 0.5);
}

/* ========================================================================
- MODUL       : inputTransaksi()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Prosedur koordinator pencatatan transaksi baru, validasi
-               input, pemotongan stok deterjen, penyimpanan file, rollback
-               bila gagal simpan, dan cetak struk transaksi.
- I.S.        : data[0..*n-1], *n, dan *stokDeterjen terdefinisi.
- F.S.        : Jika valid dan simpan berhasil, transaksi baru ditambahkan
-               ke data[], *n bertambah 1, *stokDeterjen berkurang, dan
-               kedua file diperbarui. Jika gagal/batal, state tetap konsisten.
- ======================================================================== */
void inputTransaksi(Transaksi data[], int *n, float *stokDeterjen) {
    Transaksi baru;
    int kodeLayanan = 0;
    int tarif;
    int batalEOF = 0;
    int suksesPotong = 0;
    int suksesSimpanData = 0;
    int suksesSimpanStok = 0;
    int suksesRollback = 0;
    int nomorIDTerakhir = 0;
    float butuhDeterjen = 0.0f;
    float stokLama = *stokDeterjen;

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

    if (!(*stokDeterjen > 0.0f)) {
        printf("Error: Stok deterjen kosong (0.00 gram)!\n");
        printf("Silakan tambah stok melalui menu Manajemen Deterjen terlebih dahulu.\n");
        return;
    }

    inputNamaPelanggan(baru.nama, (int)sizeof(baru.nama), &batalEOF);
    if (batalEOF) {
        return;
    }

    inputNoTelepon(baru.noTelp, (int)sizeof(baru.noTelp), &batalEOF);
    if (batalEOF) {
        return;
    }

    inputKodeLayanan(&kodeLayanan, &batalEOF);
    if (batalEOF) {
        return;
    }

    if (kodeLayanan == 1) {
        strcpy(baru.jenisLayanan, "Cuci Kering");
    } else if (kodeLayanan == 2) {
        strcpy(baru.jenisLayanan, "Cuci Setrika");
    } else {
        strcpy(baru.jenisLayanan, "Express");
    }

    inputBeratCucian(&baru.berat, &batalEOF);
    if (batalEOF) {
        return;
    }

    butuhDeterjen = hitungKebutuhanDeterjen(baru.berat);
    kurangiStokDeterjen(stokDeterjen, butuhDeterjen, &suksesPotong);
    if (!suksesPotong) {
        printf("\nError: Stok deterjen tidak mencukupi!\n");
        printf("Kebutuhan : %.2f gram | Sisa stok : %.2f gram\n",
               butuhDeterjen, *stokDeterjen);
        printf("Silakan tambah stok melalui menu Manajemen Deterjen terlebih dahulu.\n");
        return;
    }

    nomorIDTerakhir = cariNomorIDTerbesar(data, *n);
    generateID(nomorIDTerakhir, baru.id);
    tarif = ambilTarif(kodeLayanan);
    baru.totalBiaya = hitungBiayaAkhir(baru.berat, tarif);
    strcpy(baru.status, STATUS_BELUM);

    data[*n] = baru;
    (*n)++;
    simpanDataKeFile(data, *n, &suksesSimpanData);
    if (!suksesSimpanData) {
        (*n)--;
        *stokDeterjen = stokLama;
        printf("\nError: Gagal menyimpan %s! Transaksi dibatalkan agar data tetap konsisten.\n",
               NAMA_FILE);
        return;
    }

    simpanStokDeterjen(*stokDeterjen, &suksesSimpanStok);
    if (!suksesSimpanStok) {
        (*n)--;
        *stokDeterjen = stokLama;
        simpanDataKeFile(data, *n, &suksesRollback);
        printf("\nError: Gagal menyimpan %s! Transaksi dibatalkan agar stok tetap konsisten.\n",
               NAMA_FILE_DETERJEN);
        return;
    }

    cetakStrukTransaksi(&baru, tarif, butuhDeterjen, *stokDeterjen, 1);
}

/* ========================================================================
- MODUL       : normalisasiInputID()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Menormalisasi input nomor/ID (misal "5" atau "l005") menjadi
-               format standar "L005".
- I.S.        : input[] terdefinisi, idHasil[] sembarang.
- F.S.        : idHasil[] berisi "L%03d" jika valid, atau "" jika tidak valid.
- ======================================================================== */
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

/* ========================================================================
- MODUL       : cariIndeksByID()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Mencari indeks transaksi pada array berdasarkan ID target.
- INPUT       : data[], n (jumlah data), idTarget[] (string ID).
- OUTPUT      : Indeks (0..n-1) jika ditemukan, atau -1 jika tidak ditemukan.
- ======================================================================== */
int cariIndeksByID(Transaksi data[], int n, char idTarget[]) {
    int i;

    for (i = 0; i < n; i++) {
        if (strcmp(data[i].id, idTarget) == 0) {
            return i;
        }
    }

    return -1;
}

/* ========================================================================
- MODUL       : tandaiCucianSelesai()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Mengubah status satu transaksi menjadi "Selesai".
- I.S.        : (*t).status terdefinisi.
- F.S.        : (*t).status bernilai STATUS_SELESAI ("Selesai").
- ======================================================================== */
void tandaiCucianSelesai(Transaksi *t) {
    strcpy((*t).status, STATUS_SELESAI);
}

/* ========================================================================
- MODUL       : cetakTransaksiByStatus()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Menampilkan daftar transaksi yang cocok dengan statusTarget.
- I.S.        : data[0..n-1] dan statusTarget[] terdefinisi.
- F.S.        : Tabel transaksi berstatus statusTarget ditampilkan ke stdout.
- ======================================================================== */
void cetakTransaksiByStatus(Transaksi data[], int n, char statusTarget[]) {
    int i;
    int ditemukan = 0;
    char judul[64];

    snprintf(judul, sizeof(judul), "DAFTAR CUCIAN - STATUS: %s", statusTarget);
    tampilkanHeaderTabel(judul);

    for (i = 0; i < n; i++) {
        if (strcmp(data[i].status, statusTarget) == 0) {
            printf("%-5s | %-18.18s | %-13.13s | %-12.12s | %6.2f kg | Rp %-7d | %-12s\n",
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

/* ========================================================================
- MODUL       : kelolaCeklisSelesai()
- PIC         : Fajri Judika Aditya (261524011)
- DESKRIPSI   : Mengelola alur penandaan cucian yang sudah selesai via ID
-               dan menyimpannya ke data_laundry.txt.
- I.S.        : data[0..*n-1] dan *n terdefinisi.
- F.S.        : Transaksi terpilih berstatus "Selesai" di memori dan file,
-               atau batal bila pengguna mengetik 0 / mencapai EOF.
- ======================================================================== */
void kelolaCeklisSelesai(Transaksi data[], int *n) {
    char inputID[20];
    char idTarget[10];
    int i, start, end, idx;
    int jumlahBelum = 0;
    int selesai = 0;
    int suksesSimpan = 0;
    int batalEOF = 0;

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
        bacaBarisInput(inputID, (int)sizeof(inputID), &batalEOF);
        if (batalEOF) {
            return;
        }

        start = 0;
        end = (int)strlen(inputID) - 1;
        while (start <= end && (inputID[start] == ' ' || inputID[start] == '\t')) {
            start++;
        }
        while (end >= start && (inputID[end] == ' ' || inputID[end] == '\t')) {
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
                        printf("Status terbaru telah disimpan ke %s.\n", NAMA_FILE);
                    } else {
                        strcpy(data[idx].status, STATUS_BELUM);
                        printf("Error: Gagal menyimpan file %s! Perubahan status dibatalkan.\n",
                               NAMA_FILE);
                    }
                    printf("-------------------------------------------------------------\n");
                    selesai = 1;
                }
            }
        }
    } while (!selesai);
}

// PIC 2 - Muhamad Azka Fathul Azis (261524018)
/*
- MODUL     : hitungTotalBerat()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menjumlahkan berat cucian dari seluruh transaksi.
- INPUT     : data[] (array Transaksi), n (integer, jumlah transaksi).
- OUTPUT    : total berat seluruh cucian dalam kg (float; 0.0 jika n = 0).
 */
float hitungTotalBerat(Transaksi data[], int n) {
    int i;
    float total = 0.0f;
    for (i = 0; i < n; i++) {
        total += data[i].berat;
    }
    return total;
}

/*
- MODUL     : hitungTransaksiDiskon()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menghitung jumlah transaksi dengan berat di atas batas diskon (> 5.0 kg).
- INPUT     : data[] (array Transaksi), n (integer, jumlah transaksi).
- OUTPUT    : jumlah transaksi yang mendapat diskon (integer; 0 jika n = 0).
 */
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

/*
- MODUL     : hitungTotalPendapatan()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menjumlahkan total biaya dari seluruh transaksi yang tersimpan.
- INPUT     : data[] (array Transaksi), n (integer, jumlah transaksi).
- OUTPUT    : total pendapatan seluruh transaksi dalam rupiah (integer; 0 jika n = 0).
 */
int hitungTotalPendapatan(Transaksi data[], int n) {
    int i;
    int totalPendapatan = 0;
    for (i = 0; i < n; i++) {
        totalPendapatan += data[i].totalBiaya;
    }
    return totalPendapatan;
}

/*
- MODUL     : cetakRekapitulasi()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menampilkan ringkasan transaksi (jumlah, total berat, transaksi diskon, pendapatan).
- I.S.      : data[] berisi n transaksi yang siap direkap.
- F.S.      : Ringkasan 4 metrik rekapitulasi tercetak ke layar tanpa mengubah data.
 */
void cetakRekapitulasi(Transaksi data[], int n) {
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
    printf("=================================\n");
}

/*
- MODUL     : muatStokDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Membaca sisa stok deterjen dari file stok_deterjen.txt saat program dimulai.
- I.S.      : Nilai *stok belum dimuat dari file.
- F.S.      : *stok berisi nilai valid dari file; jika file belum ada atau isinya tidak valid,
-             *stok diset 0.00 dan file dibuat jika belum ada.
 */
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

/*
- MODUL     : simpanStokDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menyimpan sisa stok deterjen saat ini ke file stok_deterjen.txt.
- I.S.      : Nilai stok sudah diketahui; status *berhasil belum ditentukan.
- F.S.      : Jika file berhasil dibuka, stok tertulis ke file dan *berhasil = 1;
-             jika gagal membuka file, *berhasil = 0.
 */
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

/*
- MODUL     : hitungKebutuhanDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menghitung kebutuhan deterjen berdasarkan berat cucian (20.0 gram/kg).
- INPUT     : berat (float, berat cucian dalam kg).
- OUTPUT    : jumlah kebutuhan deterjen dalam gram (float).
 */
float hitungKebutuhanDeterjen(float berat) {
    return berat * TAKARAN_DETERJEN_PER_KG;
}

/*
- MODUL     : tambahStokDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menambahkan stok deterjen jika jumlah yang dimasukkan lebih dari 0.
- I.S.      : *stok berisi stok saat ini; jumlah adalah nilai tambahan; *berhasil belum terdefinisi.
- F.S.      : Jika jumlah > 0, *stok bertambah sebesar jumlah dan *berhasil = 1;
-             jika jumlah <= 0, *stok tidak berubah dan *berhasil = 0.
 */
void tambahStokDeterjen(float *stok, float jumlah, int *berhasil) {
    if (jumlah <= 0.0f) {
        *berhasil = 0;
        return;
    }
    *stok += jumlah;
    *berhasil = 1;
}

/*
- MODUL     : kurangiStokDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Mengurangi stok deterjen jika stok mencukupi untuk kebutuhan cucian.
- I.S.      : *stok berisi stok saat ini; kebutuhan adalah gram yang dibutuhkan; *berhasil belum terdefinisi.
- F.S.      : Jika *stok >= kebutuhan, *stok berkurang sebesar kebutuhan dan *berhasil = 1;
-             jika *stok < kebutuhan, *stok tidak berubah dan *berhasil = 0.
 */
void kurangiStokDeterjen(float *stok, float kebutuhan, int *berhasil) {
    if (*stok < kebutuhan) {
        *berhasil = 0;
        return;
    }
    *stok -= kebutuhan;
    *berhasil = 1;
}

/*
- MODUL     : bersihkanBufferInput()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Membersihkan sisa karakter di buffer stdin sampai newline atau EOF.
- I.S.      : Mungkin terdapat sisa karakter di stdin setelah pembacaan scanf.
- F.S.      : Buffer stdin bersih sehingga pembacaan input berikutnya tidak terganggu.
 */
void bersihkanBufferInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

/*
- MODUL     : tampilkanMenuDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Menampilkan sisa stok deterjen saat ini, takaran pemakaian, dan opsi submenu.
- I.S.      : Menu manajemen deterjen belum tampil di layar.
- F.S.      : Sisa stok, takaran pemakaian, dan 2 opsi submenu tercetak ke layar.
 */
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

/*
- MODUL     : bacaPilihanMenuDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Membaca pilihan submenu manajemen deterjen dari pengguna dan membersihkan buffer.
- I.S.      : *pilihan belum berisi input terbaru dari pengguna.
- F.S.      : *pilihan berisi angka pilihan pengguna, atau 0 jika input bukan angka; buffer stdin bersih.
 */
void bacaPilihanMenuDeterjen(int *pilihan) {
    printf("Pilih menu [1-2]: ");
    if (scanf("%d", pilihan) != 1) {
        *pilihan = 0;
    }
    bersihkanBufferInput();
}

/*
- MODUL     : bacaJumlahTambahStok()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Membaca jumlah gram deterjen yang ingin ditambahkan dari pengguna.
- I.S.      : *jumlah belum berisi input terbaru dari pengguna.
- F.S.      : *jumlah berisi angka desimal gram dari pengguna, atau 0.0 jika input bukan angka; buffer stdin bersih.
 */
void bacaJumlahTambahStok(float *jumlah) {
    printf("Masukkan jumlah tambah stok (gram): ");
    if (scanf("%f", jumlah) != 1) {
        *jumlah = 0.0f;
    }
    bersihkanBufferInput();
}

/*
- MODUL     : prosesTambahStok()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Meminta input tambah stok berulang sampai valid (> 0), lalu menyimpan ke file.
- I.S.      : *stok berisi nilai stok deterjen saat ini.
- F.S.      : Input diulang sampai > 0; setelah valid, *stok bertambah dan disimpan ke
-             stok_deterjen.txt disertai pesan status berhasil/gagal.
 */
void prosesTambahStok(float *stok) {
    float tambah;
    int valid = 0;
    int sukses = 0;

    do {
        bacaJumlahTambahStok(&tambah);
        tambahStokDeterjen(stok, tambah, &valid);
        if (!valid) {
            printf("Error: Jumlah tambah stok harus lebih besar dari 0! Coba lagi.\n");
        }
    } while (!valid);

    simpanStokDeterjen(*stok, &sukses);
    if (sukses) {
        printf("Stok berhasil ditambah! Sisa stok: %.2f gram\n", *stok);
    } else {
        printf("Error: Gagal menyimpan file!\n");
    }
}

/*
- MODUL     : kelolaDeterjen()
- PIC       : Muhamad Azka Fathul Azis (261524018)
- DESKRIPSI : Mengatur perulangan submenu manajemen deterjen sampai user memilih 2 (Kembali).
- I.S.      : *stok berisi nilai stok deterjen saat ini.
- F.S.      : Pilihan tidak valid memicu pesan error dan mengulang menu; perubahan stok
-             tersimpan di *stok dan file sebelum kembali ke Menu Utama.
 */
void kelolaDeterjen(float *stok) {
    int pilih;

    do {
        clearScreen();
        tampilkanMenuDeterjen(*stok);
        bacaPilihanMenuDeterjen(&pilih);

        if (pilih == 1) {
            prosesTambahStok(stok);
            jedaLayar();
        } else if (pilih != 2) {
            printf("Error: Pilihan tidak valid! Masukkan angka 1 atau 2.\n");
            jedaLayar();
        }
    } while (pilih != 2);
}

/* ========================================================================
- AWAL INTEGRASI MODUL PIC 3 - AQEEL
- Implementasi PIC 3 ditempatkan di bagian paling bawah sesuai permintaan.
- ======================================================================== */

/* =========================================================================
- PIC 3 - Aqeel Rehansage Muhammad Farhan (261524003)
- Modul Tampilan, Utilitas & Laporan (Modularized)
- ========================================================================= */

/* =========================================================================
- PROTOTIPE HELPER INTERNAL PIC 3
- Fungsi-fungsi berikut hanya digunakan di dalam file ini (static).
- ========================================================================= */

/* ========================================================================
- MODUL       : cetakBarisTransaksi()
- PIC         : Aqeel Rehansage Muhammad Farhan (261524003)
- DESKRIPSI   : Mencetak satu baris informasi transaksi ke layar.
- INPUT       : t (pointer ke data Transaksi, hanya dibaca).
- OUTPUT      : Satu baris transaksi ditampilkan ke stdout.
- ======================================================================== */
static void cetakBarisTransaksi(const Transaksi *t);

/* ========================================================================
- MODUL       : namaLayananByKode()
- PIC         : Aqeel Rehansage Muhammad Farhan (261524003)
- DESKRIPSI   : Mengonversi kode layanan menjadi nama layanan.
- INPUT       : kodeLayanan (integer; 1=Cuci Kering, 2=Cuci Setrika,
-               3=Express).
- OUTPUT      : Pointer ke string nama layanan; string kosong jika kode
-               layanan tidak dikenali.
- ======================================================================== */
static const char *namaLayananByKode(int kodeLayanan);

/* ========================================================================
- MODUL       : tampilkanSubMenuCetak()
- PIC         : Aqeel Rehansage Muhammad Farhan (261524003)
- DESKRIPSI   : Menampilkan pilihan submenu untuk fitur cetak data laundry.
- INPUT       : Tidak ada.
- OUTPUT      : Submenu cetak ditampilkan ke stdout.
- ======================================================================== */
static void tampilkanSubMenuCetak(void);

/* ========================================================================
- MODUL       : bacaPilihanCetak()
- PIC         : Aqeel Rehansage Muhammad Farhan (261524003)
- DESKRIPSI   : Membaca pilihan pengguna pada submenu cetak dan
-               membersihkan sisa karakter pada stdin.
- INPUT       : Tidak ada; nilai dibaca dari stdin.
- OUTPUT      : Nilai pilihan pengguna; 0 jika input bukan integer dan
-               -1 jika mencapai EOF.
- ======================================================================== */
static int bacaPilihanCetak(void);

/* ========================================================================
- MODUL       : bacaKodeLayanan()
- PIC         : Aqeel Rehansage Muhammad Farhan (261524003)
- DESKRIPSI   : Meminta dan membaca kode layanan sampai pengguna memasukkan
-               kode yang valid.
- INPUT       : Tidak ada; nilai dibaca dari stdin.
- OUTPUT      : Kode layanan 1-3; -1 jika mencapai EOF.
- ======================================================================== */
static int bacaKodeLayanan(void);

/* =========================================================================
- PROTOTIPE FUNGSI PUBLIK PIC 3
- Fungsi-fungsi berikut dapat dipanggil oleh bagian program lain.
- ========================================================================= */

/* ========================================================================
- MODUL       : clearScreen()
- PIC         : Aqeel Rehansage Muhammad Farhan (261524003)
- DESKRIPSI   : Membersihkan tampilan terminal sesuai sistem operasi.
- INPUT       : Tidak ada.
- OUTPUT      : Layar terminal dibersihkan.
- ======================================================================== */
void clearScreen(void);

/* ========================================================================
- MODUL       : jedaLayar()
- PIC         : Aqeel Rehansage Muhammad Farhan (261524003)
- DESKRIPSI   : Menghentikan sementara alur program sampai pengguna
-               menekan Enter atau input mencapai EOF.
- INPUT       : Tidak ada; karakter dibaca dari stdin.
- OUTPUT      : Program melanjutkan eksekusi setelah Enter atau EOF.
- ======================================================================== */
void jedaLayar(void);

/* ========================================================================
- MODUL       : tampilkanMenuUtama()
- PIC         : Aqeel Rehansage Muhammad Farhan (261524003)
- DESKRIPSI   : Menampilkan pilihan menu utama aplikasi laundry.
- INPUT       : Tidak ada.
- OUTPUT      : Menu utama ditampilkan ke stdout.
- ======================================================================== */
void tampilkanMenuUtama(void);

/* ========================================================================
- MODUL       : tampilkanHeaderTabel()
- PIC         : Aqeel Rehansage Muhammad Farhan (261524003)
- DESKRIPSI   : Menampilkan judul dan header kolom tabel transaksi.
- INPUT       : judul[] (string judul laporan, hanya dibaca).
- OUTPUT      : Judul dan header tabel ditampilkan ke stdout.
- ======================================================================== */
void tampilkanHeaderTabel(char judul[]);

/* ========================================================================
- MODUL       : cetakSemuaTransaksi()
- PIC         : Aqeel Rehansage Muhammad Farhan (261524003)
- DESKRIPSI   : Menampilkan seluruh transaksi yang tersimpan dalam array.
- INPUT       : data[] (array Transaksi, dibaca); n (jumlah transaksi).
- OUTPUT      : Seluruh baris transaksi ditampilkan; pesan khusus
-               ditampilkan jika tidak ada transaksi.
- ======================================================================== */
void cetakSemuaTransaksi(Transaksi data[], int n);

/* ========================================================================
- MODUL       : cetakTransaksiPerLayanan()
- PIC         : Aqeel Rehansage Muhammad Farhan (261524003)
- DESKRIPSI   : Menampilkan transaksi yang sesuai dengan jenis layanan
-               berdasarkan kode layanan yang diberikan.
- INPUT       : data[] (array Transaksi, dibaca); n (jumlah transaksi);
-               kodeLayanan (1=Cuci Kering, 2=Cuci Setrika, 3=Express).
- OUTPUT      : Transaksi yang cocok ditampilkan; pesan khusus ditampilkan
-               jika tidak ditemukan transaksi untuk layanan tersebut.
- ======================================================================== */
void cetakTransaksiPerLayanan(Transaksi data[], int n, int kodeLayanan);

/* ========================================================================
- MODUL       : kelolaMenuCetak()
- PIC         : Aqeel Rehansage Muhammad Farhan (261524003)
- DESKRIPSI   : Mengatur alur submenu cetak, menerima pilihan pengguna,
-               dan memanggil fungsi laporan yang sesuai.
- INPUT       : data[] (array Transaksi, dibaca); n (jumlah transaksi).
- OUTPUT      : Submenu dijalankan sampai pengguna memilih kembali,
-               atau proses input mencapai EOF.
- ======================================================================== */
void kelolaMenuCetak(Transaksi data[], int n);

/* --- Helper Internal --- */
static void cetakBarisTransaksi(const Transaksi *t) {
    printf("%-5s | %-18s | %-13s | %-12s | %6.2f kg | Rp %-7d | %-12s\n",
           t->id,
           t->nama,
           t->noTelp,
           t->jenisLayanan,
           t->berat,
           t->totalBiaya,
           t->status);
}

static const char *namaLayananByKode(int kodeLayanan) {
    if (kodeLayanan == 1) {
        return "Cuci Kering";
    } else if (kodeLayanan == 2) {
        return "Cuci Setrika";
    } else if (kodeLayanan == 3) {
        return "Express";
    }
    return "";
}

static void tampilkanSubMenuCetak(void) {
    printf("=============================================================\n");
    printf("                      CETAK DATA LAUNDRY\n");
    printf("=============================================================\n");
    printf("1. Tampilkan Seluruh Transaksi Laundry\n");
    printf("2. Tampilkan Transaksi Berdasarkan Jenis Layanan\n");
    printf("3. Tampilkan Rekapitulasi Transaksi\n");
    printf("4. Kembali ke Menu Utama\n");
    printf("-------------------------------------------------------------\n");
}

static int bacaPilihanCetak(void) {
    int pilihan = 0;
    int statusScan;
    int ch;

    printf("Pilih menu cetak [1-4]: ");
    statusScan = scanf("%d", &pilihan);
    if (statusScan == EOF) {
        return -1;
    }
    if (statusScan != 1) {
        pilihan = 0;
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* bersihkan sisa buffer */
    }
    return pilihan;
}

static int bacaKodeLayanan(void) {
    int kodeLayanan = 0;
    int statusScan;
    int ch;

    do {
        printf("Pilih Jenis Layanan:\n");
        printf("  1. Cuci Kering\n");
        printf("  2. Cuci Setrika\n");
        printf("  3. Express\n");
        printf("Masukkan kode [1-3]: ");
        statusScan = scanf("%d", &kodeLayanan);
        if (statusScan == EOF) {
            return -1;
        }
        if (statusScan != 1) {
            kodeLayanan = 0;
        }
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* bersihkan sisa buffer */
        }
        if (kodeLayanan < 1 || kodeLayanan > 3) {
            printf("Error: Pilihan layanan hanya 1, 2, atau 3!\n");
        }
    } while (kodeLayanan < 1 || kodeLayanan > 3);

    return kodeLayanan;
}

/* --- Implementasi 7 Modul Utama PIC 3 --- */

/* 1. clearScreen */
void clearScreen(void) {
    fflush(stdout);
#if defined(_WIN32) || defined(_WIN64)
    system("cls");
#else
    system("clear");
#endif
}

/* 2. jedaLayar */
void jedaLayar(void) {
    int ch;
    printf("Tekan Enter untuk melanjutkan...");
    fflush(stdout);
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* menunggu pengguna menekan Enter */
    }
}

/* 3. tampilkanMenuUtama */
void tampilkanMenuUtama(void) {
    printf("=============================================================\n");
    printf("                      APLIKASI LAUNDRY\n");
    printf("=============================================================\n");
    printf("1. Input Transaksi\n");
    printf("2. Cetak Data Laundry\n");
    printf("3. Ceklis Cucian Selesai\n");
    printf("4. Manajemen Deterjen\n");
    printf("5. Keluar Program\n");
    printf("-------------------------------------------------------------\n");
}

/* 4. tampilkanHeaderTabel */
void tampilkanHeaderTabel(char judul[]) {
    printf("===============================================================================================\n");
    printf("  %s\n", judul);
    printf("===============================================================================================\n");
    printf("%-5s | %-18s | %-13s | %-12s | %-9s | %-10s | %-12s\n",
           "ID", "Nama Pelanggan", "No. Telepon", "Layanan", "Berat", "Biaya", "Status");
    printf("-----------------------------------------------------------------------------------------------\n");
}

/* 5. cetakSemuaTransaksi */
void cetakSemuaTransaksi(Transaksi data[], int n) {
    int i;

    tampilkanHeaderTabel("LAPORAN SELURUH TRANSAKSI LAUNDRY");
    if (n == 0) {
        printf("Belum ada data transaksi laundry.\n");
    } else {
        for (i = 0; i < n; i++) {
            cetakBarisTransaksi(&data[i]);
        }
    }
    printf("===============================================================================================\n");
}

/* 6. cetakTransaksiPerLayanan */
void cetakTransaksiPerLayanan(Transaksi data[], int n, int kodeLayanan) {
    int i;
    int ditemukan = 0;
    const char *target = namaLayananByKode(kodeLayanan);

    tampilkanHeaderTabel("LAPORAN TRANSAKSI PER JENIS LAYANAN");
    printf("Filter Layanan: %s\n", target);
    printf("-----------------------------------------------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        if (strcmp(data[i].jenisLayanan, target) == 0) {
            cetakBarisTransaksi(&data[i]);
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("Belum ada transaksi untuk layanan %s.\n", target);
    }
    printf("===============================================================================================\n");
}

/* 7. kelolaMenuCetak */
void kelolaMenuCetak(Transaksi data[], int n) {
    int pilihan = 0;
    int kodeLayanan = 0;

    do {
        clearScreen();
        tampilkanSubMenuCetak();
        pilihan = bacaPilihanCetak();

        if (pilihan < 0) {
            pilihan = 4;
        } else {
            switch (pilihan) {
                case 1:
                    clearScreen();
                    cetakSemuaTransaksi(data, n);
                    jedaLayar();
                    break;
                case 2:
                    kodeLayanan = bacaKodeLayanan();
                    if (kodeLayanan < 0) {
                        return;
                    }
                    clearScreen();
                    cetakTransaksiPerLayanan(data, n, kodeLayanan);
                    jedaLayar();
                    break;
                case 3:
                    clearScreen();
                    cetakRekapitulasi(data, n);
                    jedaLayar();
                    break;
                case 4:
                    /* kembali ke menu utama */
                    break;
                default:
                    printf("Error: Pilihan tidak valid! Masukkan angka 1-4.\n");
                    jedaLayar();
                    break;
            }
        }
    } while (pilihan != 4);
}
