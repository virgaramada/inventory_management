#ifndef INVENTORY_H
#define INVENTORY_H

#include "config.h"

#define KEY_UP    1001
#define KEY_DOWN  1002
#define KEY_ENTER 1003

typedef struct {
    char kelompok[30];
    char nama[60];
    char deskripsi[120];
    double harga;
} ItemBayi;

void initInventory(const AppConfig *cfg);
void clearScreen(void);
int bacaTombol(void);
void tungguEnter(void);

void muatDataDariFile(void);
void simpanDataKeFile(void);

void tampilkanData(int jeda);
void tambahData(void);
void ubahData(void);
void hapusData(void);

#endif // INVENTORY_H
