#include <stdio.h>

#define JUMLAH_KOPI 6

// Data laporan penjualan
char namaKopi[JUMLAH_KOPI][30] = {
    "Americano",
    "Espresso",
    "Cafe Latte",
    "Caramel Macchiato",
    "Dirty Matcha",
    "Custom Blend"
};

int jumlahTerjual[JUMLAH_KOPI] = {0};
int jumlahTransaksi = 0;
int totalPendapatan = 0;

// Mencatat penjualan
void catatPenjualan(int nomorKopi, int harga) {
    if (nomorKopi < 0 || nomorKopi >= JUMLAH_KOPI) {
        return;
    }

    jumlahTransaksi++;
    jumlahTerjual[nomorKopi]++;
    totalPendapatan += harga;

    printf("\nPenjualan berhasil dicatat!\n");
}

// Menampilkan laporan penjualan
void laporanPenjualan() {
    int i;

    printf("\n===== LAPORAN PENJUALAN =====\n");
    printf("Jumlah transaksi : %d\n", jumlahTransaksi);
    printf("Total pendapatan : Rp%d\n", totalPendapatan);

    printf("\nJumlah kopi terjual:\n");

    for (i = 0; i < JUMLAH_KOPI; i++) {
        printf("%-20s : %d gelas\n",
               namaKopi[i], jumlahTerjual[i]);
    }
}

// Menampilkan status mesin
void tampilkanStatusMesin(int tingkatKotor) {
    printf("\n===== STATUS MESIN =====\n");
    printf("Tingkat kotor: %d/5\n", tingkatKotor);

    if (tingkatKotor >= 5) {
        printf("Mesin perlu dibersihkan!\n");
    } else {
        printf("Mesin siap digunakan.\n");
    }
}

// Perawatan mesin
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
