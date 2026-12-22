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

static ItemBayi daftarItem[MAX_ITEMS];
static int jumlahItem = 0;

static const char *DAFTAR_KELOMPOK[] = {
    "Baju",
    "Diapers",
    "Maternity",
    "Mainan",
    "Asesories"
};
static const int TOTAL_KELOMPOK = 5;

void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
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
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    if (ch == 27) {
        if (getchar() == 91) {
            switch (getchar()) {
                case 65: tcsetattr(STDIN_FILENO, TCSANOW, &oldt); return KEY_UP;
                case 66: tcsetattr(STDIN_FILENO, TCSANOW, &oldt); return KEY_DOWN;
            }
        }
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch == 10 || ch == 13) return KEY_ENTER;
    return ch;
#endif
}

void tungguEnter(void) {
    printf("\nTekan ENTER untuk kembali ke menu utama...");
    while (bacaTombol() != KEY_ENTER);
}

static void bacaString(char *buffer, int ukuran) {
    if (fgets(buffer, ukuran, stdin) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = 0;
    }
}

static void pilihKelompok(char *tujuan) {
    int pilihan = 0;
    while (1) {
        printf("\nPilih Kelompok Perlengkapan Bayi:\n");
        for (int i = 0; i < TOTAL_KELOMPOK; i++) {
            printf("  %d. %s\n", i + 1, DAFTAR_KELOMPOK[i]);
        }
        printf("Masukkan nomor kelompok (1-%d): ", TOTAL_KELOMPOK);
        if (scanf("%d", &pilihan) == 1 && pilihan >= 1 && pilihan <= TOTAL_KELOMPOK) {
            while (getchar() != '\n');
            strcpy(tujuan, DAFTAR_KELOMPOK[pilihan - 1]);
            return;
        }
        while (getchar() != '\n');
        printf("[!] Pilihan tidak valid. Silakan coba lagi.\n");
    }
}

void muatDataDariFile(void) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) return;

    jumlahItem = 0;
    char baris[300];
    while (fgets(baris, sizeof(baris), file) != NULL && jumlahItem < MAX_ITEMS) {
        baris[strcspn(baris, "\r\n")] = 0;
        if (strlen(baris) == 0) continue;

        char *token = strtok(baris, "|");
        if (token) strcpy(daftarItem[jumlahItem].kelompok, token);

        token = strtok(NULL, "|");
        if (token) strcpy(daftarItem[jumlahItem].nama, token);

        token = strtok(NULL, "|");
        if (token) strcpy(daftarItem[jumlahItem].deskripsi, token);

        token = strtok(NULL, "|");
        if (token) daftarItem[jumlahItem].harga = atof(token);

        jumlahItem++;
    }
    fclose(file);
}

void simpanDataKeFile(void) {
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        printf("\n[ERROR] Gagal menyimpan data ke %s!\n", FILE_NAME);
        return;
    }

    for (int i = 0; i < jumlahItem; i++) {
        fprintf(file, "%s|%s|%s|%.0f\n",
                daftarItem[i].kelompok,
                daftarItem[i].nama,
                daftarItem[i].deskripsi,
                daftarItem[i].harga);
    }
    fclose(file);
}

void tampilkanData(int jeda) {
    clearScreen();
    printf("====================================================================================================\n");
    printf("                             DAFTAR INVENTORY TOKO PERLENGKAPAN BAYI                                \n");
    printf("====================================================================================================\n");

    if (jumlahItem == 0) {
        printf("\n  [ Data inventory masih kosong ]\n\n");
    } else {
        printf("%-4s | %-12s | %-25s | %-35s | %-12s\n",
               "No", "Kelompok", "Nama Item", "Deskripsi", "Harga (Rp)");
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
    if (jumlahItem >= MAX_ITEMS) {
        printf("[!] Kapasitas penyimpanan penuh!\n");
        tungguEnter();
        return;
    }

    ItemBayi baru;
    pilihKelompok(baru.kelompok);

    printf("Nama Item        : ");
    bacaString(baru.nama, sizeof(baru.nama));

    printf("Deskripsi Item   : ");
    bacaString(baru.deskripsi, sizeof(baru.deskripsi));

    printf("Harga (Rp)       : ");
    while (scanf("%lf", &baru.harga) != 1 || baru.harga < 0) {
        while (getchar() != '\n');
        printf("[!] Harga harus berupa angka positif. Masukkan harga: ");
    }
    while (getchar() != '\n');

    daftarItem[jumlahItem++] = baru;
    simpanDataKeFile();

    printf("\n[SUKSES] Item '%s' berhasil ditambahkan dan disimpan ke %s!\n", baru.nama, FILE_NAME);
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
        while (getchar() != '\n');
        printf("[!] Pembatalan atau nomor item tidak valid.\n");
        tungguEnter();
        return;
    }
    while (getchar() != '\n');

    int idx = nomor - 1;
    printf("\n--- Mengubah Item: %s ---\n", daftarItem[idx].nama);
    printf("(Tekan ENTER langsung jika tidak ingin mengubah teks)\n");

    char konfirmasi;
    printf("Ubah kelompok saat ini (%s)? (y/n): ", daftarItem[idx].kelompok);
    scanf(" %c", &konfirmasi);
    while (getchar() != '\n');
    if (tolower(konfirmasi) == 'y') {
        pilihKelompok(daftarItem[idx].kelompok);
    }

    char inputBaru[120];
    printf("Nama Baru [%s]: ", daftarItem[idx].nama);
    bacaString(inputBaru, sizeof(inputBaru));
    if (strlen(inputBaru) > 0) strcpy(daftarItem[idx].nama, inputBaru);

    printf("Deskripsi Baru [%s]: ", daftarItem[idx].deskripsi);
    bacaString(inputBaru, sizeof(inputBaru));
    if (strlen(inputBaru) > 0) strcpy(daftarItem[idx].deskripsi, inputBaru);

    printf("Harga Baru [%.0f] (isi -1 jika tidak diubah): ", daftarItem[idx].harga);
    double hargaBaru;
    if (scanf("%lf", &hargaBaru) == 1 && hargaBaru >= 0) {
        daftarItem[idx].harga = hargaBaru;
    }
    while (getchar() != '\n');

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
        while (getchar() != '\n');
        printf("[!] Pembatalan atau nomor item tidak valid.\n");
        tungguEnter();
        return;
    }
    while (getchar() != '\n');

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
