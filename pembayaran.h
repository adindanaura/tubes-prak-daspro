int cekMember(void) {
    int member = 0;

    printf("\n------------ KONFIRMASI STATUS MEMBER --------------\n");
    printf("  [1] Member     (Diskon 20%%)\n");
    printf("  [2] Non-Member (Harga Normal)\n");
    printf("----------------------------------------------------\n");

    while (member < 1 || member > 2) {
        printf(" >> Pilih status [1-2]: ");
        scanf("%d", &member);

        if (member < 1 || member > 2) {
            printf(" [!] Pilihan tidak valid! Masukkan 1 atau 2.\n");
        }
    }

    return member;
}

int prosesPembayaran(struct Pesanan pesanan) {
    int member, diskon = 0, totalBayar, uang, kembalian;
    int indeks = pesanan.kodeMenu - 1;

    member = cekMember();
    if (member == 1) {
        diskon = pesanan.harga * 20 / 100;
    }

    totalBayar = pesanan.harga - diskon;

    printf("\n------------ RINCIAN TAGIHAN PEMBAYARAN ------------\n");
    printf("  Menu        : %s\n", daftarMenu[indeks].nama);
    printf("  Total Harga : Rp %d\n", pesanan.harga);
    printf("  Diskon      : Rp %d\n", diskon);
    printf("  Total Bayar : Rp %d\n", totalBayar);
    printf("----------------------------------------------------\n");

    do {
        printf(" >> Masukkan uang pembayaran: Rp ");
        scanf("%d", &uang);

        if (uang < totalBayar) {
            printf(" [!] Uang Anda kurang Rp %d!\n", totalBayar - uang);
        }
    } while (uang < totalBayar);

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

    return totalBayar;
}