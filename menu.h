void tampilkanTampilanAwal(struct MesinKopi mesin) {
    printf("\n====================================================\n");
    printf("       COFFEE MAKER SIMULATOR - MESIN OTOMATIS      \n");
    printf("====================================================\n");
    printf("------------- STATUS BAHAN BAKU & MESIN ------------\n");
    printf("  Air        : %d ml\n", mesin.stokAir);
    printf("  Kopi       : %d gram\n", mesin.stokKopi);
    printf("  Susu       : %d ml\n", mesin.stokSusu);
    printf("  Gula       : %d ml\n", mesin.stokGula);

    if (mesin.tingkatKotor >= 5) {
        printf("  Kebersihan : %d/5 [LOCKDOWN - PERLU DICUCI!]\n", mesin.tingkatKotor);
    } else {
        printf("  Kebersihan : %d/5 [SIAP OPERASI]\n", mesin.tingkatKotor);
    }
}

int prosesMenuPemesanan(struct Pesanan *pesanan, int pilihanUtama) {
  int pilihanMenu, pilihanUkuran, indeks;

   if (pilihanUtama == 2) {
    (*pesanan).kodeMenu = 6;
    (*pesanan).harga = daftarMenu[5].hargaDasar;
    return 1;
  }

  printf("\n---------------- DAFTAR MENU KOPI ------------------\n");
  for (int i = 0; i < 5; i++) {
    printf("  [%d] %-30s - Rp %d\n", i + 1, daftarMenu[i].nama, daftarMenu[i].hargaDasar);
  }
  printf("  [0] Batal / Kembali ke Menu Utama\n");
  printf("----------------------------------------------------\n");
  pilihanMenu = bacaRentang(" >> Pilih kopi [0-5]: ", 0, 5);

 if (pilihanMenu == 0) {
    return 0;
  }

  printf("\n---------------- PILIH UKURAN GELAS ----------------\n");
  printf("  [1] Regular (Takaran Standar)\n");
  printf("  [2] Large   (Takaran 1.5x | +Rp 5000)\n");
  printf("----------------------------------------------------\n");
  pilihanUkuran = bacaRentang(" >> Pilih ukuran [1-2]: ", 1, 2);


   indeks = pilihanMenu - 1;
  (*pesanan).kodeMenu = pilihanMenu;
  (*pesanan).butuhAir = daftarMenu[indeks].butuhAir;
  (*pesanan).butuhKopi = daftarMenu[indeks].butuhKopi;
  (*pesanan).butuhSusu = daftarMenu[indeks].butuhSusu;
  (*pesanan).harga = daftarMenu[indeks].hargaDasar;

  if (pilihanUkuran == 2) {
    (*pesanan).butuhAir = (*pesanan).butuhAir * 3 / 2;
    (*pesanan).butuhKopi = (*pesanan).butuhKopi * 3 / 2;
    (*pesanan).butuhSusu = (*pesanan).butuhSusu * 3 / 2;
    (*pesanan).harga = (*pesanan).harga + 5000;
  }

  return 1;
}
