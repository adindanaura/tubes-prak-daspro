struct Member {
  int id;
  char nama[30];
  int jumlahBeli;
};

struct Member daftarMember[50];
int jumlahMember = 0;

void daftarkanMember() {
  printf("\n------------- PENDAFTARAN MEMBER BARU --------------\n");

  if (jumlahMember >= 50) {
    printf(" [!] Kapasitas member penuh (maks 50 orang)!\n");
    return;
  }

  printf(" >> Nama member (tanpa spasi): ");
  scanf("%29s", daftarMember[jumlahMember].nama);
  while (getchar() != '\n') {
  }

  daftarMember[jumlahMember].id = 1001 + jumlahMember;
  daftarMember[jumlahMember].jumlahBeli = 0;

  printf(" [OK] Member berhasil didaftarkan!\n");
  printf("      Nama      : %s\n", daftarMember[jumlahMember].nama);
  printf("      ID Member : %d\n", daftarMember[jumlahMember].id);
  printf("----------------------------------------------------\n");

  jumlahMember = jumlahMember + 1;
}

void lihatDaftarMember() {
  printf("\n---------------- DAFTAR MEMBER KOPI ----------------\n");

  if (jumlahMember == 0) {
    printf("  Belum ada member yang terdaftar.\n");
  } else {
    for (int i = 0; i < jumlahMember; i++) {
      printf("  ID %d | %s | %d kali beli\n", daftarMember[i].id,
             daftarMember[i].nama, daftarMember[i].jumlahBeli);
    }
  }
  printf("----------------------------------------------------\n");
}

int cariMember(int id) {
  for (int i = 0; i < jumlahMember; i++) {
    if (daftarMember[i].id == id) {
      return i;
    }
  }
  return -1;
}

int cekMember() {
  int id, indeks;

  printf("\n------------ KONFIRMASI STATUS MEMBER --------------\n");
  printf("  Member mendapat diskon 20%%.\n");
  printf("----------------------------------------------------\n");
  printf(" >> Masukkan ID member (0 jika bukan member): ");
  id = bacaInt();

  indeks = -1;
  while (id != 0 && indeks == -1) {
    indeks = cariMember(id);
    if (indeks == -1) {
      printf(" [!] ID member tidak ditemukan! Masukkan lagi (0 jika bukan member): ");
      id = bacaInt();
    }
  }

  return indeks;
}

int prosesPembayaran(struct Pesanan pesanan) {
  int indeksMember, diskon, totalBayar, uang, kembalian;
  int indeks = pesanan.kodeMenu - 1;

  indeksMember = cekMember();

  if (indeksMember >= 0) {
    diskon = pesanan.harga * 20 / 100;
    printf("\n [OK] Selamat datang, %s! Diskon member 20%% diberikan.\n",
           daftarMember[indeksMember].nama);
  } else {
    diskon = 0;
  }

  totalBayar = pesanan.harga - diskon;

  printf("\n------------ RINCIAN TAGIHAN PEMBAYARAN ------------\n");
  printf("  Menu        : %s\n", daftarMenu[indeks].nama);
  printf("  Total Harga : Rp %d\n", pesanan.harga);
  printf("  Diskon      : Rp %d\n", diskon);
  printf("  Total Bayar : Rp %d\n", totalBayar);
  printf("----------------------------------------------------\n");

  printf(" >> Masukkan uang pembayaran: Rp ");
  uang = bacaInt();
  while (uang < totalBayar) {
    printf(" [!] Uang Anda kurang Rp %d! Masukkan lagi: Rp ", totalBayar - uang);
    uang = bacaInt();
  }

    kembalian = uang - totalBayar;
    printf("\n================= STRUK PEMBAYARAN =================\n");
    printf("  Menu        : %s\n", daftarMenu[indeks].nama);
    printf("  Total Harga : Rp %d\n", pesanan.harga);
    printf("  Diskon      : Rp %d\n", diskon);
    printf("  Total Bayar : Rp %d\n", totalBayar);
    printf("  Uang Bayar  : Rp %d\n", uang);
    printf("  Kembalian   : Rp %d\n", kembalian);
    printf("====================================================\n");
    printf("        Terima kasih telah memesan kopi kami!       \n");
    printf("====================================================\n");

  printf("\n================= STRUK PEMBAYARAN =================\n");
  printf("  Menu        : %s\n", daftarMenu[indeks].nama);
  if (indeksMember >= 0) {
    printf("  Member      : %s (ID %d)\n", daftarMember[indeksMember].nama,
           daftarMember[indeksMember].id);
  } else {
    printf("  Member      : -\n");
  }
  printf("  Total Harga : Rp %d\n", pesanan.harga);
  printf("  Diskon      : Rp %d\n", diskon);
  printf("  Total Bayar : Rp %d\n", totalBayar);
  printf("  Uang Bayar  : Rp %d\n", uang);
  printf("  Kembalian   : Rp %d\n", kembalian);
  printf("====================================================\n");
  printf("        Terima kasih telah memesan kopi kami!       \n");
  printf("====================================================\n");

    if (indeksMember >= 0) {
    daftarMember[indeksMember].jumlahBeli = daftarMember[indeksMember].jumlahBeli + 1;
  }

  return totalBayar;
}

void simpanMember() {
  FILE *file = fopen("member.txt", "w");

  if (file == NULL) {
    printf("\n [!] Gagal menyimpan member ke file!\n");
    return;
  }

  fprintf(file, "%d\n", jumlahMember);

  for (int i = 0; i < jumlahMember; i++) {
    fprintf(file, "%d %s %d\n", daftarMember[i].id, daftarMember[i].nama,
            daftarMember[i].jumlahBeli);
  }

  fclose(file);
}

void muatMember() {
  FILE *file = fopen("member.txt", "r");
  int jumlah;

  if (file == NULL) {
    return;
  }

  fscanf(file, "%d", &jumlah);

  if (jumlah > 50) {
    jumlah = 50;
  }

  for (int i = 0; i < jumlah; i++) {
    fscanf(file, "%d %s %d", &daftarMember[i].id, daftarMember[i].nama,
           &daftarMember[i].jumlahBeli);
  }
  jumlahMember = jumlah;

  fclose(file);
}