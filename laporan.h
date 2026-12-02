void catatPenjualan(struct MesinKopi *mesin, struct Pesanan pesanan, int totalBayar) {
  int idx = (*mesin).jumlahTransaksi;

  if (idx >= 100) {
    printf("\n [!] Kapasitas riwayat transaksi penuh!\n");
    return;
  }

  (*mesin).riwayatMenu[idx] = pesanan.kodeMenu;
  (*mesin).arrayPendapatan[idx] = totalBayar;
  (*mesin).jumlahTransaksi = idx + 1;

  printf("\n [OK] Transaksi berhasil dicatat ke laporan penjualan.\n");
}

void laporanPenjualan(struct MesinKopi mesin) {
  int jumlahTerjual[6] = {0, 0, 0, 0, 0, 0};
  int totalPendapatan = 0;
  int kode;

  for (int i = 0; i < mesin.jumlahTransaksi; i++) {
    totalPendapatan = totalPendapatan + mesin.arrayPendapatan[i];
    kode = mesin.riwayatMenu[i];
    jumlahTerjual[kode - 1]++;
  }

  printf("\n================ LAPORAN PENJUALAN =================\n");
  printf("  Jumlah Transaksi : %d\n", mesin.jumlahTransaksi);
  printf("  Total Pendapatan : Rp %d\n", totalPendapatan);
  printf("------------ RINCIAN PENJUALAN PER MENU ------------\n");
  for (int i = 0; i < 6; i++) {
    printf("  %s : %d gelas\n", daftarMenu[i].nama, jumlahTerjual[i]);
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
  pilih = bacaRentang(" >> Pilih aksi [0-1]: ", 0, 1);

  if (pilih == 1) {
    (*mesin).tingkatKotor = 0;
    printf("\n [OK] Mesin berhasil dibersihkan dan siap digunakan!\n");
  }
}

// Menyimpan kebersihan mesin dan riwayat penjualan ke file laporan.txt
void simpanLaporan(struct MesinKopi mesin) {
  FILE *file = fopen("laporan.txt", "w");

  if (file == NULL) {
    printf("\n [!] Gagal menyimpan laporan ke file!\n");
    return;
  }

  fprintf(file, "%d %d\n", mesin.tingkatKotor, mesin.jumlahTransaksi);

  for (int i = 0; i < mesin.jumlahTransaksi; i++) {
    fprintf(file, "%d %d\n", mesin.riwayatMenu[i], mesin.arrayPendapatan[i]);
  }

  fclose(file);
}

// Membaca laporan.txt (kalau filenya belum ada, pakai data awal)
void muatLaporan(struct MesinKopi *mesin) {
  FILE *file = fopen("laporan.txt", "r");

  if (file == NULL) {
    return;
  }

  fscanf(file, "%d %d", &(*mesin).tingkatKotor, &(*mesin).jumlahTransaksi);

  if ((*mesin).jumlahTransaksi > 100) {
    (*mesin).jumlahTransaksi = 100;
  }

  for (int i = 0; i < (*mesin).jumlahTransaksi; i++) {
    fscanf(file, "%d %d", &(*mesin).riwayatMenu[i], &(*mesin).arrayPendapatan[i]);
  }

  fclose(file);
}
