void catatPenjualan(struct MesinKopi *mesin, struct Pesanan pesanan, int totalBayar) {
    if ((*mesin).jumlahTransaksi >= 100) {
        printf("\n [!] Kapasitas riwayat transaksi penuh!\n");
        return;
    }

    int idx = (*mesin).jumlahTransaksi;
    (*mesin).riwayatMenu[idx] = pesanan.kodeMenu;
    (*mesin).arrayPendapatan[idx] = totalBayar;
    (*mesin).jumlahTransaksi++;

    printf("\n [OK] Transaksi berhasil dicatat ke laporan penjualan.\n");
}

void laporanPenjualan(struct MesinKopi mesin) {
    int jumlahTerjual[6] = {0};
    int totalPendapatan = 0;

    for (int i = 0; i < mesin.jumlahTransaksi; i++) {
        totalPendapatan += mesin.arrayPendapatan[i];
        int kode = mesin.riwayatMenu[i];
        if (kode >= 1 && kode <= 6) {
            jumlahTerjual[kode - 1]++;
        }
    }

    printf("\n================ LAPORAN PENJUALAN =================\n");
    printf("  Jumlah Transaksi : %d\n", mesin.jumlahTransaksi);
    printf("  Total Pendapatan : Rp %d\n", totalPendapatan);
    printf("------------ RINCIAN PENJUALAN PER MENU ------------\n");
    for (int i = 0; i < 6; i++) {
        printf("  %-20s : %d gelas\n", daftarMenu[i].nama, jumlahTerjual[i]);
    }
    printf("====================================================\n");
}

void tampilkanStatusMesin(struct MesinKopi mesin) {
    printf("\n------------- STATUS KEBERSIHAN MESIN --------------\n");
    if (mesin.tingkatKotor >= 5) {
        printf("  Tingkat Kotor : %d/5 [PERLU DIBERSIHKAN!]\n", mesin.tingkatKotor);
    } else {
        printf("  Tingkat Kotor : %d/5 [SIAP DIGUNAKAN]\n", mesin.tingkatKotor);
    }
    printf("----------------------------------------------------\n");
}

void perawatanMesin(struct MesinKopi *mesin) {
    int pilih;

    tampilkanStatusMesin(*mesin);

    printf("  [1] Bersihkan Mesin Sekarang\n");
    printf("  [0] Kembali ke Menu Admin\n");
    printf("----------------------------------------------------\n");
    printf(" >> Pilih aksi [0-1]: ");
    scanf("%d", &pilih);

    if (pilih == 1) {
        (*mesin).tingkatKotor = 0;
        printf("\n [OK] Mesin berhasil dibersihkan dan siap digunakan!\n");
    } else if (pilih != 0) {
        printf("\n [!] Pilihan tidak valid!\n");
    }
}
