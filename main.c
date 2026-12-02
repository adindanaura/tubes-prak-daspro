#include "data.h"
#include "laporan.h"
#include "menu.h"
#include "pembayaran.h"
#include "seduh.h"
#include "stok.h"

int main() {
  struct MesinKopi mesin = {.stokAir = 5000,
                            .stokKopi = 500,
                            .stokSusu = 800,
                            .stokGula = 500,
                            .tingkatKotor = 0,
                            .jumlahTransaksi = 0};

  int pilihanUtama = 1;

  while (pilihanUtama != 0) {
    tampilkanTampilanAwal(mesin);

    printf("-------------------- MENU UTAMA --------------------\n");
    printf("  [1] Pilih Menu Kopi\n");
    printf("  [2] Create Your Own Blend (Menu Kustom)\n");
    printf("  [3] Menu Admin (Stok / Cuci / Laporan)\n");
    printf("  [0] Matikan Mesin\n");
    printf("----------------------------------------------------\n");
    printf(" >> Masukkan pilihan Anda [0-3]: ");
    scanf("%d", &pilihanUtama);

    if (pilihanUtama == 0) {
      printf("\n====================================================\n");
      printf("    MESIN DIMATIKAN. TERIMA KASIH & SAMPAI JUMPA \n");
      printf("====================================================\n\n");
      break;
    } else if (pilihanUtama == 3) {
      int menuAdmin = 1;

      while (menuAdmin != 0) {
        printf("\n==================== MENU ADMIN ====================\n");
        printf("  [1] Lihat Stok Bahan\n");
        printf("  [2] Cek Stok Menipis\n");
        printf("  [3] Isi Ulang Bahan\n");
        printf("  [4] Laporan Penjualan\n");
        printf("  [5] Perawatan / Cuci Mesin\n");
        printf("  [0] Kembali ke Menu Utama\n");
        printf("----------------------------------------------------\n");
        printf(" >> Pilih menu admin [0-5]: ");
        scanf("%d", &menuAdmin);

        switch (menuAdmin) {
        case 1:
          tampilStok(mesin);
          break;
        case 2:
          cekStokMenipis(mesin);
          break;
        case 3:
          isiUlangBahan(&mesin);
          break;
        case 4:
          laporanPenjualan(mesin);
          break;
        case 5:
          perawatanMesin(&mesin);
          break;
        case 0:
          break;
        default:
          printf("\n [!] Pilihan tidak valid! Masukkan angka 0-5.\n");
        }
      }
      continue;
    } else if (pilihanUtama < 0 || pilihanUtama > 3) {
      printf("\n [!] Pilihan tidak valid! Masukkan angka 0-3.\n");
      continue;
    }

    if (mesin.tingkatKotor >= 5) {
      printf("\n [!] LOCKDOWN: Mesin terlalu kotor (5/5)! Masuk ke Menu Admin "
             "[3] untuk mencuci.\n");
      continue;
    }

    struct Pesanan pesanan;
    prosesMenuPemesanan(&pesanan, pilihanUtama);

    if (!pesanan.valid) {
      continue;
    }

    if (pesanan.isCustomBlend) {
      buatCustomBlend(&pesanan);
    } else {
      inputLevelGula(&pesanan);
    }

    if (mesin.stokAir < pesanan.butuhAir ||
        mesin.stokKopi < pesanan.butuhKopi ||
        mesin.stokSusu < pesanan.butuhSusu ||
        mesin.stokGula < pesanan.butuhGula) {
      printf("\n [!] GAGAL: Stok bahan di gudang tidak mencukupi untuk pesanan "
             "ini!\n");
      continue;
    }

    int totalBayar = prosesPembayaran(pesanan);

    mesin.stokAir -= pesanan.butuhAir;
    mesin.stokKopi -= pesanan.butuhKopi;
    mesin.stokSusu -= pesanan.butuhSusu;
    mesin.stokGula -= pesanan.butuhGula;

    prosesSeduh(pesanan);
    catatPenjualan(&mesin, pesanan, totalBayar);

    mesin.tingkatKotor++;
  }

  return 0;
}