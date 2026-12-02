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
    int gula = -1;

    printf("\n-------------- PENGATURAN LEVEL GULA ---------------\n");
    while (gula < 0 || gula > 100) {
        printf(" >> Masukkan level gula [0-100%%]: ");
        scanf("%d", &gula);

        if (gula < 0 || gula > 100) {
            printf(" [!] Level gula tidak valid! Harus 0-100%%.\n");
        }
    }

    (*pesanan).levelGula = gula;
    (*pesanan).butuhGula = gula / 5;
}

void buatCustomBlend(struct Pesanan *pesanan) {
    int gram = 0, air = 0, susu = -1, gula = -1;

    printf("\n========= CUSTOM BLEND - RACIK KOPI SENDIRI ========\n");

    while (gram < 1 || gram > 40) {
        printf(" >> Takaran kopi [1-40 gram] : ");
        scanf("%d", &gram);

        if (gram < 1 || gram > 40) {
            printf(" [!] Gram kopi di luar batas! Masukkan 1-40 gram.\n");
        }
    }

    while (air < 1 || air > 250) {
        printf(" >> Takaran air  [1-250 ml]  : ");
        scanf("%d", &air);

        if (air < 1 || air > 250) {
            printf(" [!] Air di luar batas! Masukkan 1-250 ml.\n");
        }
    }

    while (susu < 0 || susu > 200) {
        printf(" >> Takaran susu [0-200 ml]  : ");
        scanf("%d", &susu);

        if (susu < 0 || susu > 200) {
            printf(" [!] Susu di luar batas! Masukkan 0-200 ml.\n");
        }
    }

    while (gula < 0 || gula > 100) {
        printf(" >> Level gula   [0-100%%]    : ");
        scanf("%d", &gula);

        if (gula < 0 || gula > 100) {
            printf(" [!] Level gula di luar batas! Masukkan 0-100%%.\n");
        }
    }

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