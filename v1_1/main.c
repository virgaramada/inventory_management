#include <stdio.h>
#include <ctype.h>
#include "config.h"
#include "inventory.h"

int main(void) {
    AppConfig cfg;
    loadAppConfig(&cfg);
    initInventory(&cfg);
    muatDataDariFile();

    const char *opsiMenu[] = {
        "(T)ambah Data",
        "(U)bah Data",
        "(H)apus Data",
        "Tampi(l)kan Data",
        "(K)eluar"
    };
    const int jumlahMenu = 5;
    int sorotan = 0;

    while (1) {
        clearScreen();
        printf("==================================================\n");
        printf("     SISTEM INVENTORY TOKO PERLENGKAPAN BAYI      \n");
        printf("==================================================\n");
        printf(" Gunakan Panah ATAS/BAWAH + ENTER, atau tekan\n");
        printf(" huruf di dalam kurung (T / U / H / L / K):\n\n");

        for (int i = 0; i < jumlahMenu; i++) {
            if (i == sorotan) {
                printf("  >> [ %s ] <<\n", opsiMenu[i]);
            } else {
                printf("       %s\n", opsiMenu[i]);
            }
        }
        printf("==================================================\n");

        int tombol = bacaTombol();
        int pilihanEksekusi = -1;

        if (tombol == KEY_UP) {
            sorotan = (sorotan - 1 + jumlahMenu) % jumlahMenu;
        } else if (tombol == KEY_DOWN) {
            sorotan = (sorotan + 1) % jumlahMenu;
        } else if (tombol == KEY_ENTER) {
            pilihanEksekusi = sorotan;
        } else {
            char huruf = (char)tolower((unsigned char)tombol);
            if (huruf == 't')      { sorotan = 0; pilihanEksekusi = 0; }
            else if (huruf == 'u') { sorotan = 1; pilihanEksekusi = 1; }
            else if (huruf == 'h') { sorotan = 2; pilihanEksekusi = 2; }
            else if (huruf == 'l') { sorotan = 3; pilihanEksekusi = 3; }
            else if (huruf == 'k') { sorotan = 4; pilihanEksekusi = 4; }
        }

        if (pilihanEksekusi != -1) {
            switch (pilihanEksekusi) {
                case 0: tambahData(); break;
                case 1: ubahData(); break;
                case 2: hapusData(); break;
                case 3: tampilkanData(1); break;
                case 4:
                    clearScreen();
                    printf("Terima kasih! Data tersimpan aman di '%s'.\n", cfg.data_file);
                    return 0;
            }
        }
    }
    return 0;
}
