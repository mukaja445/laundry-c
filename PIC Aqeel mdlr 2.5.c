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


         10. bersihkanBufferInput()  [Helper internal static]


         11. bacaStringAman()        [Helper internal static]


         12. bacaIntegerAman()       [Helper internal static]


         13. inputDataTransaksi()    [Helper internal static]


         14. tampilkanRingkasanTransaksi() [Helper internal static]


         15. tambahTransaksi()       [Koordinator utama]


Author    : Aqeel Rehansage Muhammad Farhan (261524003)

Tim       : Tim A2 - JTK Polban

Tgl/Versi : 2026-12-22 / v3.0 (Audit-Compliant Strictly Modular)

============================================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX 100
#define NAMA_FILE "data_laundry.txt"

#define KODE_CUCI_KERING 1
#define KODE_CUCI_SETRIKA 2
#define KODE_EXPRESS 3

/* ============================================================================

DEKLARASI TIPE DATA

============================================================================ */
typedef bool boolean;

typedef enum {
STATUS_SUKSES = 0,
STATUS_PENUH,
STATUS_NAMA_INVALID,
STATUS_TELP_INVALID,
STATUS_LAYANAN_INVALID,
STATUS_BERAT_INVALID
} StatusTransaksi;

typedef struct {
char id[10];
char nama[50];
char noTelp[20];
char layanan[20];
int berat;
long totalBiaya;
} Transaksi;

/* ============================================================================

PROTOTIPE EKSTERNAL (DIPANGGIL OLEH LAPIS 2 & LAPIS 3)

============================================================================ */
long ambilTarifLayanan(int kodeLayanan);
long hitungBiayaAwal(int berat, long tarif);
long hitungNominalDiskon(long biayaAwal, int berat);
long hitungTotalBayar(long biayaAwal, long diskon);
void simpanDataKeFile(Transaksi data[], int jumlah, char namaFile[]);
void formatRupiah(long nominal, char hasil[]);

/* ============================================================================

PROTOTIPE MODUL PUBLIK (PIC: AQEEL)

============================================================================ */

/* =======================================================

MODUL     : validasiNama()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Memeriksa keabsahan input nama pelanggan.

INPUT     : nama[] (const char, tidak dimodifikasi).

OUTPUT    : true jika valid (tidak kosong, ada non-spasi,

        dan tanpa '|'); false jika tidak valid.


======================================================= */
boolean validasiNama(const char nama[]);

/* =======================================================

MODUL     : validasiNoTelp()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Memeriksa keabsahan nomor telepon pelanggan.

INPUT     : noTelp[] (const char, tidak dimodifikasi).

OUTPUT    : true jika valid; false jika tidak valid.

======================================================= */
boolean validasiNoTelp(const char noTelp[]);

/* =======================================================

MODUL     : validasiLayanan()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Memeriksa keabsahan pilihan kode layanan.

INPUT     : kodeLayanan (bilangan bulat pilihan layanan).

OUTPUT    : true jika bernilai 1, 2, atau 3; false lainnya.

======================================================= */
boolean validasiLayanan(int kodeLayanan);

/* =======================================================

MODUL     : validasiBerat()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Memeriksa keabsahan input berat cucian (kg).

INPUT     : berat (bilangan bulat berat cucian dalam kg).

OUTPUT    : true jika berat > 0; false jika berat <= 0.

======================================================= */
boolean validasiBerat(int berat);

/* =======================================================

MODUL     : konversiNamaLayanan()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Mengonversi kode layanan menjadi string literal

        nama layanan secara murni (read-only).


INPUT     : kodeLayanan (bilangan bulat 1, 2, atau 3).

OUTPUT    : "Cuci Kering", "Cuci Setrika", "Express", atau

        "Tidak Diketahui".


======================================================= */
const char *konversiNamaLayanan(int kodeLayanan);

/* =======================================================

MODUL     : generateIdTransaksi()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Membentuk ID transaksi unik berurutan berformat Lxxx.

I.S.      : nomorUrut terdefinisi (>= 1); isi idOut[] sembarang.

F.S.      : idOut[] terisi string ID berformat "L" diikuti 3 digit

        angka berawal nol (misal "L001", "L005").


======================================================= */
boolean generateIdTransaksi(int nomorUrut, char idOut[], size_t ukuranBuffer);

/* =======================================================

MODUL     : buatRecordTransaksi()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Membentuk dan mengembalikan satu struct Transaksi

        baru secara murni (tanpa mutasi pointer luar).


INPUT     : id[], nama[], noTelp[], layanan[], berat, totalBiaya.

OUTPUT    : Record Transaksi baru yang sudah terisi lengkap.

======================================================= */
Transaksi buatRecordTransaksi(const char id[], const char nama[],
const char noTelp[], const char layanan[],
int berat, long totalBiaya);

/* =======================================================

MODUL     : prosesTambahTransaksi()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Memvalidasi input, menghitung biaya melalui fungsi

        PIC lain, dan membentuk record Transaksi baru TANPA


        memodifikasi array data[] maupun jumlah.


I.S.      : nomorUrut dan seluruh parameter input terdefinisi.

F.S.      : Jika valid, *diskonOut dan *hasilOut terisi data

        transaksi baru dan mengembalikan STATUS_SUKSES.


======================================================= */
StatusTransaksi prosesTambahTransaksi(int nomorUrut,
const char nama[], const char noTelp[],
int kodeLayanan, int berat,
long *diskonOut, Transaksi *hasilOut);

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
void tambahTransaksi(Transaksi data[], int *jumlah, char namaFile[]);

/* ============================================================================

PROTOTIPE HELPER INTERNAL (STATIC / TERENKAPSULASI)

============================================================================ */
static boolean validasiStringDasar(const char teks[]);
static void bersihkanBufferInput(void);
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
snprintf(rec.layanan, sizeof(rec.layanan), "%s", (layanan != NULL) ? layanan : "");
rec.berat = berat;
rec.totalBiaya = totalBiaya;

return rec;
}

/* ============================================================================

IMPLEMENTASI LAPIS 2: TRANSACTION PROCESSING (PURE BUSINESS LOGIC)

============================================================================ */

/* =======================================================

MODUL     : prosesTambahTransaksi()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Memvalidasi input, menghitung biaya melalui fungsi

        PIC lain, dan membentuk record Transaksi baru TANPA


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
long tarif;
long biayaAwal;
long diskon;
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
tarif = ambilTarifLayanan(kodeLayanan);
biayaAwal = hitungBiayaAwal(berat, tarif);
diskon = hitungNominalDiskon(biayaAwal, berat);
totalBiaya = hitungTotalBayar(biayaAwal, diskon);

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

MODUL     : bersihkanBufferInput()

PIC       : Aqeel Rehansage Muhammad Farhan (261524003)

DESKRIPSI : Mengosongkan sisa karakter pada stream stdin.

I.S.      : Stream stdin mungkin menyisakan karakter/newline.

F.S.      : Sisa karakter hingga '\n' atau EOF dikonsumsi.

======================================================= /
static void bersihkanBufferInput(void) {
int ch;
while ((ch = getchar()) != '\n' && ch != EOF) {
/ mengonsumsi sisa karakter buffer */
}
}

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

DESKRIPSI : Memformat nominal dan menampilkan ringkasan

        transaksi yang berhasil dicatat.


I.S.      : hasil dan diskon terdefinisi.

F.S.      : Ringkasan transaksi tampil rapi di layar.

======================================================= */
static void tampilkanRingkasanTransaksi(const Transaksi *hasil, long diskon) {
char strBiaya[30];

formatRupiah(hasil->totalBiaya, strBiaya);
printf("\nTransaksi berhasil dicatat!\n");
printf("ID: %s | Layanan: %s | Berat: %d kg | Total Biaya: Rp%s",
hasil->id, hasil->layanan, hasil->berat, strBiaya);
if (diskon > 0L) {
printf(" (Diskon 10%% diterapkan)");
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
Transaksi hasil;
StatusTransaksi status;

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

/* Mutasi penyimpanan hanya dilakukan di koordinator */
data[*jumlah] = hasil;
(*jumlah)++;

simpanDataKeFile(data, *jumlah, namaFile);
tampilkanRingkasanTransaksi(&hasil, diskon);
}