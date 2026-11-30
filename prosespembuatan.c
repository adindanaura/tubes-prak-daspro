#include <stdio.h>

void prosesSeduh(int menuKopi, int levelGula) {
    int i;

    if (menuKopi == 1) printf("\n--- PROSEDUR SEDUH AMERICANO (Gula %d%%) ---\n", levelGula);
    else if (menuKopi == 2) printf("\n--- PROSEDUR SEDUH ESPRESSO (Gula %d%%) ---\n", levelGula);
    else if (menuKopi == 3) printf("\n--- PROSEDUR SEDUH CAFE LATTE (Gula %d%%) ---\n", levelGula);
    else if (menuKopi == 4) printf("\n--- PROSEDUR SEDUH CARAMEL MACCHIATO (Gula %d%%) ---\n", levelGula);
    else if (menuKopi == 5) printf("\n--- PROSEDUR SEDUH DIRTY MATCHA (Gula %d%%) ---\n", levelGula);
    else printf("\n--- PROSEDUR SEDUH CUSTOM BLEND (Gula %d%%) ---\n", levelGula);

    for (i = 1; i <= 4; i++) {
        if (i == 1) printf("Langkah 1: Menggiling biji kopi pilihan\n");
        else if (i == 2) printf("Langkah 2: Memanaskan air ke suhu optimal\n");
        else if (i == 3) printf("Langkah 3: Proses ekstraksi kopi\n");
        else printf("Langkah 4: Menambahkan takaran gula %d%%\n", levelGula);
    }
    printf(">>> SUCCESS! Kopi siap disajikan! <<<\n");
}

void buatKopiStandar(void) {
    int kopi = 0, gula = -1;

    while (kopi < 1 || kopi > 5) {
        printf("\n--- KOPI STANDAR ---\n");
        printf("1. Americano\n");
        printf("2. Espresso\n");
        printf("3. Cafe Latte\n");
        printf("4. Caramel Macchiato\n");
        printf("5. Dirty Matcha\n");
        printf("Pilih kopi (1-5): ");
        scanf("%d", &kopi);
        if (kopi < 1 || kopi > 5) {
            printf("Pilihan tidak valid! Pilih angka 1-5.\n");
        }
    }

    while (gula < 0 || gula > 100) {
        printf("Level gula (0-100%%): ");
        scanf("%d", &gula);
        if (gula < 0 || gula > 100) {
            printf("Level gula tidak valid! Harus 0-100%%.\n");
        }
    }

    prosesSeduh(kopi, gula);
}

void buatCustomBlend(void) {
    int gram = 0, air = 0, gula = -1;

    printf("\n--- CUSTOM BLEND ---\n");

    while (gram < 1 || gram > 40) {
        printf("Gram kopi (1-40): ");
        scanf("%d", &gram);
        if (gram < 1 || gram > 40) {
            printf("[SALAH] Gram kopi di luar batas! Masukkan 1-40 gram.\n");
        }
    }

    while (air < 1 || air > 250) {
        printf("Air dalam ml (1-250): ");
        scanf("%d", &air);
        if (air < 1 || air > 250) {
            printf("[SALAH] Air di luar batas! Masukkan 1-250 ml.\n");
        }
    }

    while (gula < 0 || gula > 100) {
        printf("Level gula (0-100%%): ");
        scanf("%d", &gula);
        if (gula < 0 || gula > 100) {
            printf("[SALAH] Level gula di luar batas! Masukkan 0-100%%.\n");
        }
    }

    printf("\n=== EVALUASI RACIKAN ===\n");
    if (air < gram * 3) {
        printf("Catatan Rasio: [PERINGATAN] Air terlalu sedikit, kopi akan terasa sangat pekat.\n");
    } else if (air > 200 && gram < 12) {
        printf("Catatan Rasio: [PERINGATAN] Kopi terlalu encer karena air kebanyakan.\n");
    } else if (gula > 90) {
        printf("Catatan Rasio: [PERINGATAN] Gula sangat tinggi (>90%%), kopi akan sangat manis.\n");
    } else {
        printf("Catatan Rasio: [PAS] Perbandingan kopi, air, dan gula sudah seimbang.\n");
    }

    printf("Resep Anda: %d gram kopi, %d ml air, gula %d%%\n", gram, air, gula);
    prosesSeduh(6, gula);
}

int main(void) {
    int pilihan = 0;

    while (pilihan != 3) {
        printf("\n===== MENU UTAMA =====\n");
        printf("1. Kopi Standar\n");
        printf("2. Custom Blend\n");
        printf("3. Keluar\n");
        printf("Pilih menu (1-3): ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                buatKopiStandar();
                break;
            case 2:
                buatCustomBlend();
                break;
            case 3:
                printf("Terima kasih, sampai jumpa!\n");
                break;
            default:
                printf("Pilihan tidak valid! Pilih 1, 2, atau 3.\n");
                break;
        }
    }

    return 0;
}