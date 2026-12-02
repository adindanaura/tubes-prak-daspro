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

void prosesMenuPemesanan(struct Pesanan *pesanan, int pilihanUtama) {
  int pilihanMenu, pilihanUkuran;

  (*pesanan).valid = 0;
  (*pesanan).isCustomBlend = 0;

  if (pilihanUtama == 2) {
    (*pesanan).kodeMenu = 6;
    (*pesanan).isCustomBlend = 1;
    (*pesanan).harga = daftarMenu[5].hargaDasar;
    (*pesanan).valid = 1;
    return;
  }

  printf("\n---------------- DAFTAR MENU KOPI ------------------\n");
  for (int i = 0; i < 5; i++) {
    printf("  [%d] %s - Rp %d\n", i + 1, daftarMenu[i].nama,
           daftarMenu[i].hargaDasar);
  }
  printf("  [0] Batal / Kembali ke Menu Utama\n");
  printf("----------------------------------------------------\n");
  printf(" >> Pilih kopi [0-5]: ");
  scanf("%d", &pilihanMenu);

  if (pilihanMenu == 0) {
    return;
  } else if (pilihanMenu < 1 || pilihanMenu > 5) {
    printf("\n [!] Pilihan kopi tidak valid! Masukkan angka 0-5.\n");
    return;
  }

  int indeks = pilihanMenu - 1;
  (*pesanan).kodeMenu = pilihanMenu;

  printf("\n---------------- PILIH UKURAN GELAS ----------------\n");
  printf("  [1] Regular (Takaran Standar)\n");
  printf("  [2] Large   (Takaran 1.5x | +Rp 5000)\n");
  printf("----------------------------------------------------\n");
  printf(" >> Pilih ukuran [1-2]: ");
  scanf("%d", &pilihanUkuran);

  if (pilihanUkuran < 1 || pilihanUkuran > 2) {
    printf("\n [!] Pilihan ukuran tidak valid! Pesanan dibatalkan.\n");
    return;
  }

  (*pesanan).butuhAir = daftarMenu[indeks].butuhAir;
  (*pesanan).butuhKopi = daftarMenu[indeks].butuhKopi;
  (*pesanan).butuhSusu = daftarMenu[indeks].butuhSusu;
  (*pesanan).harga = daftarMenu[indeks].hargaDasar;
  (*pesanan).valid = 1;

  if (pilihanUkuran == 2) {
    (*pesanan).butuhAir = (int)((*pesanan).butuhAir * 1.5);
    (*pesanan).butuhKopi = (int)((*pesanan).butuhKopi * 1.5);
    (*pesanan).butuhSusu = (int)((*pesanan).butuhSusu * 1.5);
    (*pesanan).harga += 5000;
  }
}
