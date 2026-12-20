#include <stdio.h>
#include <string.h>ougasbcjbajbc

#define BATAS_BERAT_DISKON 5.0f

typedef struct {
    char id[10];
    char nama[50];
    char noTelp[20];
    char jenisLayanan[20];
    float berat;
    int totalBiaya;
} Transaksi;

int hitungJumlahTransaksi(int n);
float hitungTotalBerat(Transaksi data[], int n);
int hitungTransaksiDiskon(Transaksi data[], int n);
int hitungTotalPendapatan(Transaksi data[], int n);

int main(void) {
    Transaksi data[3] = {
        {"L001", "Budi", "08123456789", "Cuci Kering", 3.0f, 15000},
        {"L002", "Siti", "08987654321", "Cuci Setrika", 6.0f, 37800},
        {"L003", "Andi", "08555666777", "Express", 2.0f, 20000}
    };
    int n = 3;

    printf("=== HASIL UJI MODUL REKAPITULASI ===\n");
    printf("Jumlah Transaksi          : %d\n", hitungJumlahTransaksi(n));
    printf("Total Berat Cucian        : %.2f kg\n", hitungTotalBerat(data, n));
    printf("Transaksi Mendapat Diskon : %d\n", hitungTransaksiDiskon(data, n));
    printf("Total Pendapatan          : Rp %d\n", hitungTotalPendapatan(data, n));

    return 0;
}

int hitungJumlahTransaksi(int n) {
    return n;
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
