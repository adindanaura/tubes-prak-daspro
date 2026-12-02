#include <stdio.h>

struct MenuKopi {
  char nama[30];
  int butuhAir;
  int butuhKopi;
  int butuhSusu;
  int hargaDasar;
};

struct MesinKopi {
  int stokAir;
  int stokKopi;
  int stokSusu;
  int stokGula;
  int tingkatKotor;
  int arrayPendapatan[100];
  int riwayatMenu[100];
  int jumlahTransaksi;
};

struct Pesanan {
  int kodeMenu;
  int butuhAir;
  int butuhKopi;
  int butuhSusu;
  int butuhGula;
  int levelGula;
  int harga;
  int valid;
  int isCustomBlend;
};

struct MenuKopi daftarMenu[6] = {{"Americano", 150, 15, 0, 18000},
                                 {"Espresso", 50, 15, 0, 15000},
                                 {"Cafe Latte", 100, 15, 150, 22000},
                                 {"Caramel Macchiato", 100, 15, 150, 25000},
                                 {"Dirty Matcha", 80, 15, 150, 26000},
                                 {"Custom Blend", 0, 0, 0, 25000}};