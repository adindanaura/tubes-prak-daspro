(stok.h)
void tampilStok(struct MesinKopi mesin) {
    printf("\n-------------- DAFTAR STOK BAHAN BAKU --------------\n");
    printf("  [1] Air  : %d ml \t(Min: 1000 ml) -> %s\n", mesin.stokAir,  mesin.stokAir  < 1000 ? "MENIPIS" : "AMAN");
    printf("  [2] Kopi : %d gram \t(Min: 100 g)   -> %s\n", mesin.stokKopi, mesin.stokKopi < 100  ? "MENIPIS" : "AMAN");
    printf("  [3] Susu : %d ml \t(Min: 300 ml)  -> %s\n", mesin.stokSusu, mesin.stokSusu < 300  ? "MENIPIS" : "AMAN");
    printf("  [4] Gula : %d ml \t(Min: 200 ml)  -> %s\n", mesin.stokGula, mesin.stokGula < 200  ? "MENIPIS" : "AMAN");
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

    if (!ada) {
        printf("  [OK] Semua stok bahan masih aman mencukupi.\n");
    }
    printf("----------------------------------------------------\n");
}

void isiUlangBahan(struct MesinKopi *mesin) {
    int pilih, tambah, ruangKosong, kapasitas;
    int *targetStok;
    char *namaBahan, *satuan;

    tampilStok(*mesin);

    printf(" >> Pilih bahan yang diisi ulang [1-4]: ");
    scanf("%d", &pilih);

    if (pilih < 1 || pilih > 4) {
        printf(" [!] Nomor bahan tidak valid!\n");
        return;
    }

    if (pilih == 1) {
        targetStok = &(*mesin).stokAir;
        kapasitas = 10000;
        namaBahan = "Air";
        satuan = "ml";
    } else if (pilih == 2) {
        targetStok = &(*mesin).stokKopi;
        kapasitas = 1000;
        namaBahan = "Kopi";
        satuan = "gram";
    } else if (pilih == 3) {
        targetStok = &(*mesin).stokSusu;
        kapasitas = 3000;
        namaBahan = "Susu";
        satuan = "ml";
    } else {
        targetStok = &(*mesin).stokGula;
        kapasitas = 1000;
        namaBahan = "Gula";
        satuan = "ml";
    }

    ruangKosong = kapasitas - *targetStok;

    printf(" >> Jumlah isi ulang %s (%s), maks %d: ", namaBahan, satuan, ruangKosong);
    scanf("%d", &tambah);

    if (tambah <= 0) {
        printf(" [!] Jumlah harus lebih dari 0!\n");
    } else if (tambah > ruangKosong) {
        printf(" [!] Melebihi kapasitas gudang (%d %s)!\n", kapasitas, satuan);
    } else {
        *targetStok += tambah;
        printf(" [OK] Stok %s berhasil ditambah menjadi %d %s.\n", namaBahan, *targetStok, satuan);
    }
}