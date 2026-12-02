#include "data.h"
#include "laporan.h"
#include "menu.h"
#include "pembayaran.h"
#include "seduh.h"
#include "stok.h"

void menuAdmin(struct MesinKopi *mesin) {
  int pilih = 1;

  while (pilih != 0) {
    printf("\n==================== MENU ADMIN ====================\n");
    printf("  [1] Lihat Stok Bahan\n");
    printf("  [2] Cek Stok Menipis\n");
    printf("  [3] Isi Ulang Bahan\n");
    printf("  [4] Laporan Penjualan\n");
    printf("  [5] Perawatan / Cuci Mesin\n");
    printf("  [6] Daftarkan Member Baru\n");
    printf("  [7] Lihat Daftar Member\n");
    printf("  [0] Kembali ke Menu Utama\n");
    printf("----------------------------------------------------\n");
    pilih = bacaRentang(" >> Pilih menu admin [0-7]: ", 0, 7);

    switch (pilih) {
    case 1:
      tampilStok(*mesin);
      break;
    case 2:
      cekStokMenipis(*mesin);
      break;
    case 3:
      isiUlangBahan(mesin);
      simpanStok(*mesin);
      break;
    case 4:
      laporanPenjualan(*mesin);
      break;
    case 5:
      perawatanMesin(mesin);
      simpanLaporan(*mesin);
      break;
    case 6:
      daftarkanMember();
      simpanMember();
      break;
    case 7:
      lihatDaftarMember();
      break;
    case 0:
      break;
    }
  }

  int main() {
    struct MesinKopi mesin;
    struct Pesanan pesanan;
    int pilihanUtama = 1;
    int pesananJadi, totalBayar;

    mesin.stokAir = 5000;
    mesin.stokKopi = 500;
    mesin.stokSusu = 800;
    mesin.stokGula = 500;
    mesin.tingkatKotor = 0;
    mesin.jumlahTransaksi = 0;

    muatStok(&mesin);
    muatLaporan(&mesin);
    muatMember();

    while (pilihanUtama != 0) {
      tampilkanTampilanAwal(mesin);

      printf("-------------------- MENU UTAMA --------------------\n");
      printf("  [1] Pilih Menu Kopi\n");
      printf("  [2] Create Your Own Blend (Menu Kustom)\n");
      printf("  [3] Menu Admin (Stok / Cuci / Laporan)\n");
      printf("  [0] Matikan Mesin\n");
      printf("----------------------------------------------------\n");
      pilihanUtama = bacaRentang(" >> Masukkan pilihan Anda [0-3]: ", 0, 3);

      if (pilihanUtama == 0) {
        printf("\n====================================================\n");
        printf("    MESIN DIMATIKAN. TERIMA KASIH & SAMPAI JUMPA \n");
        printf("====================================================\n\n");
      } else if (pilihanUtama == 3) {
        menuAdmin(&mesin);
      } else if (mesin.tingkatKotor >= 5) {
        printf("\n [!] LOCKDOWN: Mesin terlalu kotor (5/5)! Masuk ke Menu "
               "Admin [3] untuk mencuci.\n");
      } else {
        pesananJadi = prosesMenuPemesanan(&pesanan, pilihanUtama);

        if (pesananJadi == 1) {
          if (pilihanUtama == 2) {
            buatCustomBlend(&pesanan);
          } else {
            inputLevelGula(&pesanan);
          }

          if (stokCukup(mesin, pesanan) == 0) {
            printf("\n [!] GAGAL: Stok bahan di gudang tidak mencukupi untuk "
                   "pesanan ini!\n");
          } else {
            totalBayar = prosesPembayaran(pesanan);

            mesin.stokAir = mesin.stokAir - pesanan.butuhAir;
            mesin.stokKopi = mesin.stokKopi - pesanan.butuhKopi;
            mesin.stokSusu = mesin.stokSusu - pesanan.butuhSusu;
            mesin.stokGula = mesin.stokGula - pesanan.butuhGula;

            prosesSeduh(pesanan);
            catatPenjualan(&mesin, pesanan, totalBayar);

            mesin.tingkatKotor = mesin.tingkatKotor + 1;

            simpanStok(mesin);
            simpanLaporan(mesin);
            simpanMember();
          }
        }
      }
    }

    return 0;
  }