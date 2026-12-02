void tampilStatus(int stok, int minimum) {
  if (stok < minimum) {
    printf("MENIPIS\n");
  } else {
    printf("AMAN\n");
  }
}

void tampilStok(struct MesinKopi mesin) {
  printf("\n-------------- DAFTAR STOK BAHAN BAKU --------------\n");
  printf("  [1] Air  : %d ml (Min: 1000 ml) -> ", mesin.stokAir);
  tampilStatus(mesin.stokAir, 1000);
  printf("  [2] Kopi : %d gram (Min: 100 g) -> ", mesin.stokKopi);
  tampilStatus(mesin.stokKopi, 100);
  printf("  [3] Susu : %d ml (Min: 300 ml) -> ", mesin.stokSusu);
  tampilStatus(mesin.stokSusu, 300);
  printf("  [4] Gula : %d ml (Min: 200 ml) -> ", mesin.stokGula);
  tampilStatus(mesin.stokGula, 200);
  printf("----------------------------------------------------\n");
}

void cekStokMenipis(struct MesinKopi mesin) {
  int ada = 0;

  printf("\n------------ CEK PERINGATAN STOK MENIPIS -----------\n");

  if (mesin.stokAir < 1000) {
    printf("  [!] Air tinggal %d ml (minimum 1000 ml)\n", mesin.stokAir);
    ada = 1;
  }
  if (mesin.stokKopi < 100) {
    printf("  [!] Kopi tinggal %d gram (minimum 100 gram)\n", mesin.stokKopi);
    ada = 1;
  }
  if (mesin.stokSusu < 300) {
    printf("  [!] Susu tinggal %d ml (minimum 300 ml)\n", mesin.stokSusu);
    ada = 1;
  }
  if (mesin.stokGula < 200) {
    printf("  [!] Gula tinggal %d ml (minimum 200 ml)\n", mesin.stokGula);
    ada = 1;
  }

  if (ada == 0) {
    printf("  [OK] Semua stok bahan masih aman mencukupi.\n");
  }
  printf("----------------------------------------------------\n");
}

// Mengembalikan 1 kalau semua bahan cukup untuk pesanan, 0 kalau tidak.
int stokCukup(struct MesinKopi mesin, struct Pesanan pesanan) {
  if (mesin.stokAir < pesanan.butuhAir) {
    return 0;
  }
  if (mesin.stokKopi < pesanan.butuhKopi) {
    return 0;
  }
  if (mesin.stokSusu < pesanan.butuhSusu) {
    return 0;
  }
  if (mesin.stokGula < pesanan.butuhGula) {
    return 0;
  }
  return 1;
}

void isiUlangBahan(struct MesinKopi *mesin) {
  int pilih, tambah, kapasitas, stokSekarang, ruangKosong;

  tampilStok(*mesin);
  pilih = bacaRentang(" >> Pilih bahan yang diisi ulang [1-4]: ", 1, 4);

  if (pilih == 1) {
    kapasitas = 10000;
    stokSekarang = (*mesin).stokAir;
  } else if (pilih == 2) {
    kapasitas = 1000;
    stokSekarang = (*mesin).stokKopi;
  } else if (pilih == 3) {
    kapasitas = 3000;
    stokSekarang = (*mesin).stokSusu;
  } else {
    kapasitas = 1000;
    stokSekarang = (*mesin).stokGula;
  }

  ruangKosong = kapasitas - stokSekarang;

  if (ruangKosong <= 0) {
    printf(" [!] Stok bahan ini sudah penuh!\n");
    return;
  }

  printf(" >> Jumlah isi ulang (maks %d): ", ruangKosong);
  tambah = bacaInt();

  if (tambah <= 0) {
    printf(" [!] Jumlah harus lebih dari 0!\n");
  } else if (tambah > ruangKosong) {
    printf(" [!] Melebihi kapasitas gudang (%d)!\n", kapasitas);
  } else {
    if (pilih == 1) {
      (*mesin).stokAir = (*mesin).stokAir + tambah;
    } else if (pilih == 2) {
      (*mesin).stokKopi = (*mesin).stokKopi + tambah;
    } else if (pilih == 3) {
      (*mesin).stokSusu = (*mesin).stokSusu + tambah;
    } else {
      (*mesin).stokGula = (*mesin).stokGula + tambah;
    }
    printf(" [OK] Stok berhasil ditambah sebanyak %d.\n", tambah);
  }
}

// Menyimpan stok bahan ke file stok.txt
void simpanStok(struct MesinKopi mesin) {
  FILE *file = fopen("stok.txt", "w");

  if (file == NULL) {
    printf("\n [!] Gagal menyimpan stok ke file!\n");
    return;
  }

  fprintf(file, "%d %d %d %d\n", mesin.stokAir, mesin.stokKopi,
          mesin.stokSusu, mesin.stokGula);

  fclose(file);
}

// Membaca stok bahan dari stok.txt (kalau filenya belum ada, pakai stok awal)
void muatStok(struct MesinKopi *mesin) {
  FILE *file = fopen("stok.txt", "r");

  if (file == NULL) {
    return;
  }

  fscanf(file, "%d %d %d %d", &(*mesin).stokAir, &(*mesin).stokKopi,
         &(*mesin).stokSusu, &(*mesin).stokGula);

  fclose(file);
}
