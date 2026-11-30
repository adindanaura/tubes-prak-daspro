#include <stdio.h>

#define JUMLAH_KOPI 6

typedef struct {
    char nama[30];
    int jumlahTerjual;
} Kopi;

Kopi daftarKopi[JUMLAH_KOPI] = {
    {"Americano"},
    {"Espresso"},
    {"Cafe Latte"},
    {"Caramel Macchiato"},
    {"Dirty Matcha"},
    {"Custom Blend"}
};

int jumlahTransaksi = 0;
int totalPendapatan = 0;

void catatPenjualan(int nomorKopi, int harga) {
    if (nomorKopi < 0 || nomorKopi >= JUMLAH_KOPI) {
        return;
    }

    jumlahTransaksi++;
    daftarKopi[nomorKopi].jumlahTerjual++;
    totalPendapatan += harga;

    printf("\nPenjualan berhasil dicatat!\n");
}

void laporanPenjualan() {
    int i;

    printf("\n===== LAPORAN PENJUALAN =====\n");
    printf("Jumlah transaksi : %d\n", jumlahTransaksi);
    printf("Total pendapatan : Rp%d\n", totalPendapatan);

    printf("\nJumlah kopi terjual:\n");

    for (i = 0; i < JUMLAH_KOPI; i++) {
        printf("%-20s : %d gelas\n",
               daftarKopi[i].nama,
               daftarKopi[i].jumlahTerjual);
    }
}

void tampilkanStatusMesin(int tingkatKotor) {
    printf("\n===== STATUS MESIN =====\n");
    printf("Tingkat kotor: %d/5\n", tingkatKotor);

    if (tingkatKotor >= 5) {
        printf("Mesin perlu dibersihkan!\n");
    } else {
        printf("Mesin siap digunakan.\n");
    }
}

void perawatanMesin(int *tingkatKotor) {
    int pilih;

    tampilkanStatusMesin(*tingkatKotor);

    printf("\n1. Bersihkan mesin\n");
    printf("2. Kembali\n");
    printf("Pilih: ");
    scanf("%d", &pilih);

    if (pilih == 1) {
        *tingkatKotor = 0;
        printf("Mesin berhasil dibersihkan!\n");
        printf("Mesin siap digunakan kembali.\n");
    } else if (pilih == 2) {
        printf("Kembali ke menu utama.\n");
    } else {
        printf("Pilihan tidak valid!\n");
    }
}
