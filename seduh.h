void prosesSeduh(struct Pesanan pesanan) {
  int indeks = pesanan.kodeMenu - 1;

  printf("\n============== PROSEDUR PENYEDUHAN KOPI ==============\n");
  printf("  Menu       : %s\n", daftarMenu[indeks].nama);
  printf("  Level Gula : %d%%\n", pesanan.levelGula);
  printf("----------------------------------------------------\n");
  printf("  [1] Menggiling biji kopi pilihan...\n");
  printf("  [2] Memanaskan air ke suhu optimal...\n");
  printf("  [3] Mengekstraksi espresso & racikan...\n");
  printf("  [4] Menambahkan takaran gula %d%%...\n", pesanan.levelGula);
  printf("----------------------------------------------------\n");
  printf("  [OK] Kopi siap disajikan! Selamat menikmati.\n");
  printf("====================================================\n");
}

void inputLevelGula(struct Pesanan *pesanan) {
  int gula;

  printf("\n-------------- PENGATURAN LEVEL GULA ---------------\n");
  gula = bacaRentang(" >> Masukkan level gula [0-100]: ", 0, 100);

  (*pesanan).levelGula = gula;
  (*pesanan).butuhGula = gula / 5;
}

void buatCustomBlend(struct Pesanan *pesanan) {
  int gram, air, susu, gula;

  printf("\n========= CUSTOM BLEND - RACIK KOPI SENDIRI ========\n");

  gram = bacaRentang(" >> Takaran kopi [1-40 gram] : ", 1, 40);
  air = bacaRentang(" >> Takaran air  [1-250 ml]  : ", 1, 250);
  susu = bacaRentang(" >> Takaran susu [0-200 ml]  : ", 0, 200);
  gula = bacaRentang(" >> Level gula   [0-100]     : ", 0, 100);

  printf("\n------------- EVALUASI RACIKAN CUSTOM --------------\n");
  printf("Komposisi : %d g kopi, %d ml air, %d ml susu, gula %d%%\n", gram, air, susu, gula);
  if (air < gram * 3) {
    printf("Catatan : [!] Air terlalu sedikit, kopi sangat pekat.\n");
  } else if (air > 200 && gram < 12) {
    printf("Catatan : [!] Terlalu encer karena air kebanyakan.\n");
  } else if (gula > 90) {
    printf("Catatan : [!] Gula sangat tinggi (>90%%), sangat manis.\n");
  } else {
    printf("Catatan : [OK] Rasio kopi, air, dan gula sudah seimbang.\n");
  }
  printf("----------------------------------------------------\n");

  (*pesanan).butuhKopi = gram;
  (*pesanan).butuhAir = air;
  (*pesanan).butuhSusu = susu;
  (*pesanan).levelGula = gula;
  (*pesanan).butuhGula = gula / 5;
}
