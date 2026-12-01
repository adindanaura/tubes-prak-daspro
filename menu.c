#include <stdio.h>

void tampilkanTampilanAwal(int stokAir, int stokKopi, int stokSusu,
                           int tingkatKotor) {
  printf("\n====================================================\n");
  printf("       COFFEE MAKER SIMULATOR - MESIN OTOMATIS      \n");
  printf("====================================================\n");
  printf(" [STATUS BAHAN BAKU SAAT INI]\n");
  printf("  * Air        : %d ml\n", stokAir);
  printf("  * Kopi       : %d gram\n", stokKopi);
  printf("  * Susu       : %d ml\n", stokSusu);
  printf("  * Kebersihan : %d/5 ", tingkatKotor);

  if (tingkatKotor >= 5) {
    printf("(LOCKDOWN - PERLU DICUCI!)\n");
  } else {
    printf("(SIAP OPERASI)\n");
  }
  printf("----------------------------------------------------\n");
}

int prosesMenuPemesanan(char namaPesanan[], int *butuhAir, int *butuhKopi,
                        int *butuhSusu, int *hargaPesanan, int *isCustomBlend) {
  char namaMenu[3][20] = {"Espresso", "Americano", "Cafe Latte"};
  int resep[3][3] = {{50, 15, 0}, {150, 15, 0}, {100, 15, 150}};

  int hargaDasar[3] = {15000, 18000, 22000};

  int pilihanMenu;
  int pilihanUkuran;

  printf(" [DAFTAR MENU KOPI]\n");
  for (int i = 0; i < 3; i++) {
    printf("  [%d] %-12s - Rp %d\n", i + 1, namaMenu[i], hargaDasar[i]);
  }
  printf("  [4] Create Your Own Blend (Menu Kustom)\n");
  printf("  [5] Menu Admin (Isi Ulang / Cuci / Laporan)\n");
  printf("  [0] Matikan Mesin\n");
  printf("----------------------------------------------------\n");
  printf(" Masukkan pilihan Anda [0-5]: ");
  scanf("%d", &pilihanMenu);

  if (pilihanMenu == 0) {
    return 0;
  } else if (pilihanMenu == 5) {
    return 2;
  } else if (pilihanMenu < 1 || pilihanMenu > 5) {
    printf("\n [!] Pilihan menu tidak valid! Masukkan angka 0 sampai 5.\n");
    return -1;
  }

  *kodeMenu = pilihanMenu;

  if (pilihanMenu == 4) {
    *kodeUkuran = 0;
    *isCustomBlend = 1;
    *butuhAir = 0;
    *butuhKopi = 0;
    *butuhSusu = 0;
    *hargaPesanan = 25000;
    return 1;
  }

  int indeks = pilihanMenu - 1;
  (*pesanan).kodeMenu = pilihanMenu;

  printf("\n [PILIH UKURAN GELAS]\n");
  printf("  [1] Regular (Takaran Standar)\n");
  printf("  [2] Large   (Takaran 1.5x | +Rp 5.000)\n");
  printf(" Pilih ukuran [1-2]: ");
  scanf("%d", &pilihanUkuran);

  if (pilihanUkuran < 1 || pilihanUkuran > 2) {
    printf("\n %s[!] Pilihan ukuran tidak valid! Pesanan dibatalkan.%s\n",
           MERAH, RESET);
    return -1;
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

  return 1;
}
