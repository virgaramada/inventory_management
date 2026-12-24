#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "inventory.h"

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

static ItemBayi daftarItem[MAX_CAPACITY];
static int jumlahItem = 0;
static AppConfig appCfg;

static const char *DAFTAR_KELOMPOK[] = {
    "Baju",
    "Diapers",
    "Maternity",
    "Mainan",
    "Asesories"
};
static const int TOTAL_KELOMPOK = 5;

void initInventory(const AppConfig *cfg) {
    if (cfg != NULL) {
        appCfg = *cfg;
    } else {
        loadAppConfig(&appCfg);
    }
}

void clearScreen(void) {
#ifdef _WIN32
    int res = system("cls");
    (void)res;
#else
    /* ANSI escape sequence: faster, safer, and avoids system() warnings on Linux */
    printf("\033[2J\033[H");
    fflush(stdout);
#endif
}

int bacaTombol(void) {
#ifdef _WIN32
    int ch = _getch();
    if (ch == 0 || ch == 224) {
        switch (_getch()) {
            case 72: return KEY_UP;
            case 80: return KEY_DOWN;
        }
    }
    if (ch == 13) return KEY_ENTER;
    return ch;
#else
    struct termios oldt, newt;
    int ch;
    if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
        return getchar();
    }
    newt = oldt;
    newt.c_lflag &= (tcflag_t)~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    ch = getchar();
    if (ch == 27) {
        int next1 = getchar();
        if (next1 == 91) {
            int next2 = getchar();
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
            if (next2 == 65) return KEY_UP;
            if (next2 == 66) return KEY_DOWN;
            return ch;
        }
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch == 10 || ch == 13) return KEY_ENTER;
    return ch;
#endif
}

void tungguEnter(void) {
    printf("\nTekan ENTER untuk kembali ke menu utama...");
    fflush(stdout);
    while (bacaTombol() != KEY_ENTER);
}

static void bersihkanBufferInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void bacaString(char *buffer, size_t ukuran) {
    if (fgets(buffer, (int)ukuran, stdin) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = 0;
    }
}

static void pilihKelompok(char *tujuan, size_t ukuranTujuan) {
    int pilihan = 0;
    while (1) {
        printf("\nPilih Kelompok Perlengkapan Bayi:\n");
        for (int i = 0; i < TOTAL_KELOMPOK; i++) {
            printf("  %d. %s\n", i + 1, DAFTAR_KELOMPOK[i]);
        }
        printf("Masukkan nomor kelompok (1-%d): ", TOTAL_KELOMPOK);
        if (scanf("%d", &pilihan) == 1 && pilihan >= 1 && pilihan <= TOTAL_KELOMPOK) {
            bersihkanBufferInput();
            strncpy(tujuan, DAFTAR_KELOMPOK[pilihan - 1], ukuranTujuan - 1);
            tujuan[ukuranTujuan - 1] = '\0';
            return;
        }
        bersihkanBufferInput();
        printf("[!] Pilihan tidak valid. Silakan coba lagi.\n");
    }
}

void muatDataDariFile(void) {
    FILE *file = fopen(appCfg.data_file, "r");
    if (file == NULL) return;

    jumlahItem = 0;
    char baris[320];
    char delimStr[2] = { appCfg.delimiter, '\0' };

    while (fgets(baris, sizeof(baris), file) != NULL && jumlahItem < appCfg.max_items) {
        baris[strcspn(baris, "\r\n")] = 0;
        if (strlen(baris) == 0) continue;

        char *token = strtok(baris, delimStr);
        if (token) {
            strncpy(daftarItem[jumlahItem].kelompok, token, sizeof(daftarItem[jumlahItem].kelompok) - 1);
            daftarItem[jumlahItem].kelompok[sizeof(daftarItem[jumlahItem].kelompok) - 1] = '\0';
        }

        token = strtok(NULL, delimStr);
        if (token) {
            strncpy(daftarItem[jumlahItem].nama, token, sizeof(daftarItem[jumlahItem].nama) - 1);
            daftarItem[jumlahItem].nama[sizeof(daftarItem[jumlahItem].nama) - 1] = '\0';
        }

        token = strtok(NULL, delimStr);
        if (token) {
            strncpy(daftarItem[jumlahItem].deskripsi, token, sizeof(daftarItem[jumlahItem].deskripsi) - 1);
            daftarItem[jumlahItem].deskripsi[sizeof(daftarItem[jumlahItem].deskripsi) - 1] = '\0';
        }

        token = strtok(NULL, delimStr);
        if (token) {
            daftarItem[jumlahItem].harga = atof(token);
        }

        jumlahItem++;
    }
    fclose(file);
}

void simpanDataKeFile(void) {
    FILE *file = fopen(appCfg.data_file, "w");
    if (file == NULL) {
        printf("\n[ERROR] Gagal menyimpan data ke %s!\n", appCfg.data_file);
        return;
    }

    for (int i = 0; i < jumlahItem; i++) {
        fprintf(file, "%s%c%s%c%s%c%.0f\n",
                daftarItem[i].kelompok, appCfg.delimiter,
                daftarItem[i].nama, appCfg.delimiter,
                daftarItem[i].deskripsi, appCfg.delimiter,
                daftarItem[i].harga);
    }
    fclose(file);
}

void tampilkanData(int jeda) {
    clearScreen();
    if (appCfg.show_header) {
        printf("====================================================================================================\n");
        printf("                             DAFTAR INVENTORY TOKO PERLENGKAPAN BAYI                                \n");
        printf("====================================================================================================\n");
    }

    if (jumlahItem == 0) {
        printf("\n  [ Data inventory masih kosong ]\n\n");
    } else {
        char kolomHarga[32];
        snprintf(kolomHarga, sizeof(kolomHarga), "Harga (%s)", appCfg.currency_symbol);
        printf("%-4s | %-12s | %-25s | %-35s | %-12s\n",
               "No", "Kelompok", "Nama Item", "Deskripsi", kolomHarga);
        printf("----------------------------------------------------------------------------------------------------\n");
        for (int i = 0; i < jumlahItem; i++) {
            printf("%-4d | %-12s | %-25s | %-35s | %12.0f\n",
                   i + 1,
                   daftarItem[i].kelompok,
                   daftarItem[i].nama,
                   daftarItem[i].deskripsi,
                   daftarItem[i].harga);
        }
    }
    printf("====================================================================================================\n");
    if (jeda) tungguEnter();
}

void tambahData(void) {
    clearScreen();
    printf("=== TAMBAH DATA PERLENGKAPAN BAYI ===\n");
    if (jumlahItem >= appCfg.max_items) {
        printf("[!] Kapasitas penyimpanan penuh (maks %d item)!\n", appCfg.max_items);
        tungguEnter();
        return;
    }

    ItemBayi baru;
    memset(&baru, 0, sizeof(ItemBayi));
    pilihKelompok(baru.kelompok, sizeof(baru.kelompok));

    printf("Nama Item          : ");
    bacaString(baru.nama, sizeof(baru.nama));

    printf("Deskripsi Item     : ");
    bacaString(baru.deskripsi, sizeof(baru.deskripsi));

    printf("Harga (%s)         : ", appCfg.currency_symbol);
    while (scanf("%lf", &baru.harga) != 1 || baru.harga < 0) {
        bersihkanBufferInput();
        printf("[!] Harga harus berupa angka positif. Masukkan harga: ");
    }
    bersihkanBufferInput();

    daftarItem[jumlahItem++] = baru;
    simpanDataKeFile();

    printf("\n[SUKSES] Item '%s' berhasil ditambahkan dan disimpan ke %s!\n", baru.nama, appCfg.data_file);
    tungguEnter();
}

void ubahData(void) {
    tampilkanData(0);
    if (jumlahItem == 0) {
        tungguEnter();
        return;
    }

    int nomor;
    printf("\nMasukkan nomor item yang ingin diubah (0 untuk batal): ");
    if (scanf("%d", &nomor) != 1 || nomor <= 0 || nomor > jumlahItem) {
        bersihkanBufferInput();
        printf("[!] Pembatalan atau nomor item tidak valid.\n");
        tungguEnter();
        return;
    }
    bersihkanBufferInput();

    int idx = nomor - 1;
    printf("\n--- Mengubah Item: %s ---\n", daftarItem[idx].nama);
    printf("(Tekan ENTER langsung jika tidak ingin mengubah teks)\n");

    char konfirmasi;
    printf("Ubah kelompok saat ini (%s)? (y/n): ", daftarItem[idx].kelompok);
    if (scanf(" %c", &konfirmasi) == 1) {
        bersihkanBufferInput();
        if (tolower((unsigned char)konfirmasi) == 'y') {
            pilihKelompok(daftarItem[idx].kelompok, sizeof(daftarItem[idx].kelompok));
        }
    } else {
        bersihkanBufferInput();
    }

    char inputBaru[120];
    printf("Nama Baru [%s]: ", daftarItem[idx].nama);
    bacaString(inputBaru, sizeof(inputBaru));
    if (strlen(inputBaru) > 0) {
        strncpy(daftarItem[idx].nama, inputBaru, sizeof(daftarItem[idx].nama) - 1);
        daftarItem[idx].nama[sizeof(daftarItem[idx].nama) - 1] = '\0';
    }

    printf("Deskripsi Baru [%s]: ", daftarItem[idx].deskripsi);
    bacaString(inputBaru, sizeof(inputBaru));
    if (strlen(inputBaru) > 0) {
        strncpy(daftarItem[idx].deskripsi, inputBaru, sizeof(daftarItem[idx].deskripsi) - 1);
        daftarItem[idx].deskripsi[sizeof(daftarItem[idx].deskripsi) - 1] = '\0';
    }

    printf("Harga Baru [%.0f] (isi -1 jika tidak diubah): ", daftarItem[idx].harga);
    double hargaBaru;
    if (scanf("%lf", &hargaBaru) == 1 && hargaBaru >= 0) {
        daftarItem[idx].harga = hargaBaru;
    }
    bersihkanBufferInput();

    simpanDataKeFile();
    printf("\n[SUKSES] Data item berhasil diperbarui!\n");
    tungguEnter();
}

void hapusData(void) {
    tampilkanData(0);
    if (jumlahItem == 0) {
        tungguEnter();
        return;
    }

    int nomor;
    printf("\nMasukkan nomor item yang sudah tidak dijual / akan dihapus (0 untuk batal): ");
    if (scanf("%d", &nomor) != 1 || nomor <= 0 || nomor > jumlahItem) {
        bersihkanBufferInput();
        printf("[!] Pembatalan atau nomor item tidak valid.\n");
        tungguEnter();
        return;
    }
    bersihkanBufferInput();

    int idx = nomor - 1;
    char namaTerhapus[60];
    strcpy(namaTerhapus, daftarItem[idx].nama);

    for (int i = idx; i < jumlahItem - 1; i++) {
        daftarItem[i] = daftarItem[i + 1];
    }
    jumlahItem--;
    simpanDataKeFile();

    printf("\n[SUKSES] Item '%s' berhasil dihapus dari daftar!\n", namaTerhapus);
    tungguEnter();
}
