#include <stdio.h>

int cekMember() {
    int member;

    printf("\nApakah Anda member?\n");
    printf("1. Ya\n");
    printf("2. Tidak\n");
    printf("Pilih: ");
    scanf("%d", &member);

    return member;
}

int prosesPembayaran(int totalHarga) {
    int member, diskon = 0;
    int totalBayar, uang, kembalian;

    member = cekMember();

    if (member == 1) {
        diskon = totalHarga * 20 / 100;
    }

    totalBayar = totalHarga - diskon;

    printf("\nTotal harga : Rp%d\n", totalHarga);
    printf("Diskon      : Rp%d\n", diskon);
    printf("Total bayar : Rp%d\n", totalBayar);

    do {
        printf("Masukkan uang: Rp");
        scanf("%d", &uang);

        if (uang < totalBayar) {
            printf("Uang kurang!\n");
        }

    } while (uang < totalBayar);

    kembalian = uang - totalBayar;

    printf("\nKembalian: Rp%d\n", kembalian);
    printf("Terima kasih!\n");

    return totalBayar;
}

int main() {
    int totalHarga = 22000;

    prosesPembayaran(totalHarga);

    return 0;
}