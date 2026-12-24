#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// --- Original: single file source --- 

#ifdef _WIN32
    #include <conio.h>
    #define CLEAR_SCREEN() system("cls")
#else
    #include <termios.h>
    #include <unistd.h>
    #define CLEAR_SCREEN() system("clear")
#endif

#define MAX_ITEMS 100
#define FILE_NAME "inventory.txt"

typedef struct {
    char kelompok[30];
    char nama[60];
    char deskripsi[120];
    double harga;
} ItemBayi;

ItemBayi daftarItem[MAX_ITEMS];
int jumlahItem = 0;

const char *DAFTAR_KELOMPOK[] = {
    "Baju",
    "Diapers",
    "Maternity",
    "Mainan",
    "Asesories"
};
const int TOTAL_KELOMPOK = 5;

// --- FUNGSI INPUT KEYBOARD LINTAS PLATFORM (PANAH & SHORTCUT) ---
int bacaTombol(void) {
#ifdef _WIN32
    int ch = _getch();
    if (ch == 0 || ch == 224) {
        switch (_getch()) {
            case 72: return 1001; // Panah Atas
            case 80: return 1002; // Panah Bawah
        }
    }
    if (ch == 13) return 1003; // Enter
    return ch;
#else
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    if (ch == 27) { // Escape sequence untuk tombol panah di macOS/Linux
        if (getchar() == 91) {
            switch (getchar()) {
                case 65: tcsetattr(STDIN_FILENO, TCSANOW, &oldt); return 1001; // Panah Atas
                case 66: tcsetattr(STDIN_FILENO, TCSANOW, &oldt); return 1002; // Panah Bawah
            }
        }
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch == 10 || ch == 13) return 1003; // Enter
    return ch;
#endif
}

// --- FUNGSI MANAJEMEN FILE TEKS ---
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

// --- FUNGSI BANTU INPUT ---
void bacaString(char *buffer, int ukuran) {
    if (fgets(buffer, ukuran, stdin) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = 0;
    }
}

void pilihKelompok(char *tujuan) {
    int pilihan = 0;
    while (1) {
        printf("\nPilih Kelompok Perlengkapan Bayi:\n");
        for (int i = 0; i < TOTAL_KELOMPOK; i++) {
            printf("  %d. %s\n", i + 1, DAFTAR_KELOMPOK[i]);
        }
        printf("Masukkan nomor kelompok (1-%d): ", TOTAL_KELOMPOK);
        if (scanf("%d", &pilihan) == 1 && pilihan >= 1 && pilihan <= TOTAL_KELOMPOK) {
            while (getchar() != '\n'); // Bersihkan buffer
            strcpy(tujuan, DAFTAR_KELOMPOK[pilihan - 1]);
            return;
        }
        while (getchar() != '\n');
        printf("[!] Pilihan tidak valid. Silakan coba lagi.\n");
    }
}

void tungguEnter(void) {
    printf("\nTekan ENTER untuk kembali ke menu utama...");
    while (bacaTombol() != 1003);
}

// --- FITUR UTAMA APLIKASI ---
void tampilkanData(int jeda) {
    CLEAR_SCREEN();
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
    CLEAR_SCREEN();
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

// --- MENU UTAMA INTERAKTIF ---
int main(void) {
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
        CLEAR_SCREEN();
        printf("==================================================\n");
        printf("     SISTEM INVENTORY TOKO PERLENGKAPAN BAYI      \n");
        printf("==================================================\n");
        printf(" Gunakan Panah ATAS/BAWAH + ENTER, atau tekan\n");
        printf(" huruf di dalam kurung (T / U / H / L / K):\n\n");

        for (int i = 0; i < jumlahMenu; i++) {
            if (i == sorotan) {
                // Sorotan menu aktif
                printf("  >> [ %s ] <<\n", opsiMenu[i]);
            } else {
                printf("       %s\n", opsiMenu[i]);
            }
        }
        printf("==================================================\n");

        int tombol = bacaTombol();
        int pilihanEksekusi = -1;

        if (tombol == 1001) { // Panah Atas
            sorotan = (sorotan - 1 + jumlahMenu) % jumlahMenu;
        } else if (tombol == 1002) { // Panah Bawah
            sorotan = (sorotan + 1) % jumlahMenu;
        } else if (tombol == 1003) { // Enter
            pilihanEksekusi = sorotan;
        } else {
            // Cek shortcut huruf
            char huruf = tolower((char)tombol);
        if (huruf == 't') { sorotan = 0; pilihanEksekusi = 0; }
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
                  CLEAR_SCREEN();
                  printf("Terima kasih! Data tersimpan aman di '%s'.\n", FILE_NAME);
                  return 0;
           }
        }
     }
    return 0;
}
