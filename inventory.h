#ifndef INVENTORY_H
#define INVENTORY_H

#define MAX_ITEMS 100
#define FILE_NAME "inventory.txt"

// Kode tombol khusus navigasi
#define KEY_UP    1001
#define KEY_DOWN  1002
#define KEY_ENTER 1003

typedef struct {
    char kelompok[30];
    char nama[60];
    char deskripsi[120];
    double harga;
} ItemBayi;

// Fungsi Input & Terminal
void clearScreen(void);
int bacaTombol(void);
void tungguEnter(void);

// Fungsi Manajemen File Teks
void muatDataDariFile(void);
void simpanDataKeFile(void);

// Fungsi Fitur Utama CRUD
void tampilkanData(int jeda);
void tambahData(void);
void ubahData(void);
void hapusData(void);

#endif // INVENTORY_H
