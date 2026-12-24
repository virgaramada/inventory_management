#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

// struktur data barang
struct barang
{
    int kelompok;
    char nama[100];
    char deskripsi[100];
    long harga;
};

// data kelompok barang
struct barang data[200];
int jumlah = 0;
char namaKelompok[5][20] = {"Baju", "Diapers", "Maternity", "Mainan", "Asesories"};

#ifdef _WIN32
HANDLE hOut;
#endif

/* === ABSTRAKSI TERMINAL LINTAS PLATFORM (WINDOWS / MAC / LINUX) === */

#ifndef _WIN32
static int pending_key = -1;

int read_raw_char(void)
{
    struct termios oldt, newt;
    unsigned char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    newt.c_cc[VMIN] = 1;
    newt.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int n = (int)read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return (n > 0) ? ch : -1;
}
#endif

int getch_app(void)
{
#ifdef _WIN32
    return _getch();
#else
    if (pending_key != -1)
    {
        int k = pending_key;
        pending_key = -1;
        return k;
    }

    int c = read_raw_char();
    if (c == 27) // Escape atau awal dari arrow key
    {
        struct termios oldt, newt;
        unsigned char seq[2];
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        newt.c_cc[VMIN] = 0;
        newt.c_cc[VTIME] = 1; // timeout 0.1 detik
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);

        int n1 = (int)read(STDIN_FILENO, &seq[0], 1);
        int n2 = 0;
        if (n1 == 1 && seq[0] == '[')
        {
            n2 = (int)read(STDIN_FILENO, &seq[1], 1);
        }
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

        if (n1 == 1 && seq[0] == '[' && n2 == 1)
        {
            if (seq[1] == 'A') { pending_key = 72; return 224; } // Atas
            if (seq[1] == 'B') { pending_key = 80; return 224; } // Bawah
            if (seq[1] == 'C') { pending_key = 77; return 224; } // Kanan
            if (seq[1] == 'D') { pending_key = 75; return 224; } // Kiri
        }
        return 27; // Tombol Esc
    }
    if (c == '\n') return 13; // Enter di macOS/Linux -> samakan dengan 13
    return c;
#endif
}

/* ALAT BANTU TAMPILAN */

void initTerminal(void)
{
#ifdef _WIN32
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleOutputCP(65001); // Aktifkan UTF-8 untuk karakter kotak
    system("mode con cols=80 lines=30");
    system("title Toko Perlengkapan Bayi");
#else
    printf("\033]0;Toko Perlengkapan Bayi\007");
    printf("\033[8;30;80t");
    fflush(stdout);
#endif
}

void cleanupTerminal(void)
{
#ifdef _WIN32
    SetConsoleTextAttribute(hOut, 7);
    system("cls");
#else
    printf("\033[0m\033[2J\033[H");
    fflush(stdout);
#endif
}

void clearScreen(void)
{
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
    fflush(stdout);
#endif
}

void gotoxy(int x, int y)
{
#ifdef _WIN32
    COORD c;
    c.X = (SHORT)x;
    c.Y = (SHORT)y;
    SetConsoleCursorPosition(hOut, c);
#else
    printf("\033[%d;%dH", y + 1, x + 1);
    fflush(stdout);
#endif
}

void warna(int w)
{
#ifdef _WIN32
    SetConsoleTextAttribute(hOut, (WORD)w);
#else
    static const int ansi_fg[16] = {
        30, 34, 32, 36, 31, 35, 33, 37,
        90, 94, 92, 96, 91, 95, 93, 97
    };
    static const int ansi_bg[16] = {
        40, 44, 42, 46, 41, 45, 43, 47,
        100, 104, 102, 106, 101, 105, 103, 107
    };
    int fg = w & 0x0F;
    int bg = (w >> 4) & 0x0F;
    printf("\033[%d;%dm", ansi_fg[fg], ansi_bg[bg]);
#endif
}

void kursor(int tampil)
{
#ifdef _WIN32
    CONSOLE_CURSOR_INFO ci;
    ci.dwSize = 20;
    ci.bVisible = tampil;
    SetConsoleCursorInfo(hOut, &ci);
#else
    if (tampil)
        printf("\033[?25h");
    else
        printf("\033[?25l");
    fflush(stdout);
#endif
}

void ulangStr(const char *s, int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%s", s);
}

void ulang(int c, int n)
{
    int i;
    for (i = 0; i < n; i++)
        putchar(c);
}

void teksDi(int x, int y, const char *s)
{
    gotoxy(x, y);
    printf("%s", s);
}

void bersih(int x, int y, int w, int h)
{
    int i;
    warna(7);
    for (i = 0; i < h; i++)
    {
        gotoxy(x, y + i);
        ulang(' ', w);
    }
}

void kotak(int x, int y, int w, int h)
{
    int i;
    gotoxy(x, y);
    printf("┌");
    ulangStr("─", w - 2);
    printf("┐");
    for (i = 1; i < h - 1; i++)
    {
        gotoxy(x, y + i);
        printf("│");
        gotoxy(x + w - 1, y + i);
        printf("│");
    }
    gotoxy(x, y + h - 1);
    printf("└");
    ulangStr("─", w - 2);
    printf("┘");
}

void info(int x, int y, const char *teks, int w)
{
    gotoxy(x, y);
    warna(w);
    printf("%-60s", teks);
    warna(7);
}

/* INPUT */

void inputTeks(char *s, int panjang)
{
    int i, c;
    if (fgets(s, panjang, stdin) == NULL)
    {
        s[0] = '\0';
        return;
    }
    if (strchr(s, '\n') == NULL)
    {
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    s[strcspn(s, "\n")] = '\0';
    for (i = 0; s[i] != '\0'; i++)
        if (s[i] == '|')
            s[i] = '-';
}

void inputDi(int x, int y, int lebar, char *s)
{
    gotoxy(x, y);
    warna(112);
    ulang(' ', lebar);
    gotoxy(x, y);
    kursor(1);
    fflush(stdout);
    inputTeks(s, lebar + 1);
    kursor(0);
    warna(7);
}

long ambilAngka(char *teks, int *ok)
{
    long hasil = 0;
    int i, ada = 0;
    *ok = 1;
    for (i = 0; teks[i] != '\0'; i++)
    {
        if (teks[i] >= '0' && teks[i] <= '9')
        {
            if (hasil > 99999999)
                *ok = 0;
            else
                hasil = hasil * 10 + (teks[i] - '0');
            ada = 1;
        }
        else if (teks[i] != '.' && teks[i] != ' ')
            *ok = 0;
    }
    if (ada == 0)
        *ok = 0;
    return hasil;
}

void formatHarga(long h, char *out)
{
    char angka[30], hasil[40];
    int i, j, n, hitung;
    sprintf(angka, "%ld", h);
    n = (int)strlen(angka);
    j = 0;
    hitung = 0;
    for (i = n - 1; i >= 0; i--)
    {
        if (hitung > 0 && hitung % 3 == 0)
            hasil[j++] = '.';
        hasil[j++] = angka[i];
        hitung++;
    }
    strcpy(out, "Rp ");
    for (i = j - 1; i >= 0; i--)
        out[3 + j - 1 - i] = hasil[i];
    out[3 + j] = '\0';
}

/* FILE */

void bacaFile(void)
{
    FILE *f;
    char baris[400];
    jumlah = 0;
    f = fopen("inventory.txt", "r");
    if (f == NULL)
        return;
    while (fgets(baris, 400, f) != NULL && jumlah < 200)
    {
        if (sscanf(baris, "%d|%99[^|]|%99[^|]|%ld",
                   &data[jumlah].kelompok,
                   data[jumlah].nama,
                   data[jumlah].deskripsi,
                   &data[jumlah].harga) == 4)
        {
            if (data[jumlah].kelompok >= 0 && data[jumlah].kelompok <= 4)
                jumlah++;
        }
    }
    fclose(f);
}

void simpanFile(void)
{
    FILE *f;
    int i;
    f = fopen("inventory.txt", "w");
    if (f == NULL)
        return;
    for (i = 0; i < jumlah; i++)
        fprintf(f, "%d|%s|%s|%ld\n",
                data[i].kelompok,
                data[i].nama,
                data[i].deskripsi,
                data[i].harga);
    fclose(f);
}

/* KERANGKA HALAMAN */

void kerangka(const char *judul, const char *hint)
{
    warna(7);
    clearScreen();
    warna(63);
    gotoxy(0, 0);
    ulang(' ', 80);
    gotoxy(0, 1);
    ulang(' ', 80);
    gotoxy(0, 2);
    ulang(' ', 80);
    teksDi(2, 1, "TOKO PERLENGKAPAN BAYI");
    teksDi(78 - (int)strlen(judul), 1, judul);
    warna(7);
    kotak(0, 3, 80, 24);
    warna(112);
    gotoxy(0, 27);
    printf(" %-78s", hint);
    warna(7);
    fflush(stdout);
}

void pesan(const char *teks, int w)
{
    info(2, 22, teks, w);
    info(2, 23, "Tekan sembarang tombol untuk kembali...", 8);
    fflush(stdout);
    getch_app();
}

int dialog(const char *a, const char *b)
{
    int pilih = 0, tombol;
    bersih(20, 10, 40, 8);
    kotak(20, 10, 40, 8);
    teksDi(22, 10, " Konfirmasi ");
    gotoxy(22, 12);
    printf("%-36.36s", a);
    gotoxy(22, 13);
    printf("%-36.36s", b);
    while (1)
    {
        gotoxy(27, 15);
        if (pilih == 1)
            warna(79);
        else
            warna(7);
        printf("  Ya  ");
        warna(7);
        printf("      ");
        if (pilih == 0)
            warna(47);
        else
            warna(7);
        printf(" Tidak ");
        warna(7);
        fflush(stdout);
        tombol = getch_app();
        if (tombol == 224 || tombol == 0)
        {
            tombol = getch_app();
            if (tombol == 75)
                pilih = 1;
            else if (tombol == 77)
                pilih = 0;
        }
        else if (tombol == 13)
            return pilih;
        else if (tombol == 'y' || tombol == 'Y')
            return 1;
        else if (tombol == 'n' || tombol == 'N' || tombol == 't' || tombol == 'T' || tombol == 27)
            return 0;
    }
}

/* MENU UTAMA */

void gambarMenu(int pilih)
{
    int i;
    char menu[5][30] = {"(T)ambah Data", "(U)bah Data", "(H)apus Data", "Tampi(l)kan Data", "(K)eluar"};
    for (i = 0; i < 5; i++)
    {
        gotoxy(3, 6 + i * 2);
        if (i == pilih)
            warna(46);
        else
            warna(7);
        printf(" %-22s ", menu[i]);
    }
    warna(7);
    fflush(stdout);
}

void ringkasan(void)
{
    int hitung[5], k, i, maks, panjang;
    for (k = 0; k < 5; k++)
        hitung[k] = 0;
    for (i = 0; i < jumlah; i++)
        hitung[data[i].kelompok]++;
    maks = 1;
    for (k = 0; k < 5; k++)
        if (hitung[k] > maks)
            maks = hitung[k];
    bersih(31, 6, 46, 9);
    warna(14);
    teksDi(32, 6, "RINGKASAN INVENTORY");
    for (k = 0; k < 5; k++)
    {
        panjang = hitung[k] * 20 / maks;
        gotoxy(32, 8 + k);
        warna(7);
        printf("%-11s ", namaKelompok[k]);
        warna(11);
        ulangStr("█", panjang);
        warna(7);
        ulang(' ', 20 - panjang);
        printf(" %d", hitung[k]);
    }
    gotoxy(32, 14);
    printf("Total item : %d", jumlah);
    fflush(stdout);
}

void gambarHome(void)
{
    kerangka("Menu Utama", "Panah atas/bawah: pindah menu | Enter: pilih | T U H L K: pintasan");
    kotak(2, 5, 26, 11);
    teksDi(4, 5, " MENU ");
    kotak(30, 5, 48, 11);
    kotak(2, 17, 76, 6);
    teksDi(4, 17, " INFORMASI ");
    teksDi(4, 19, "Kelola daftar inventory toko perlengkapan bayi dengan mudah.");
    teksDi(4, 20, "Kelompok : Baju | Diapers | Maternity | Mainan | Asesories");
    teksDi(4, 21, "File data: inventory.txt");
    ringkasan();
}

int pilihMenu(void)
{
    int pilih = 0, tombol;
    gambarHome();
    gambarMenu(pilih);
    while (1)
    {
        tombol = getch_app();
        if (tombol == 224 || tombol == 0)
        {
            tombol = getch_app();
            if (tombol == 72)
                pilih--;
            else if (tombol == 80)
                pilih++;
            if (pilih < 0)
                pilih = 4;
            else if (pilih > 4)
                pilih = 0;
            gambarMenu(pilih);
        }
        else if (tombol == 13)
            return pilih;
        else if (tombol == 't' || tombol == 'T')
            return 0;
        else if (tombol == 'u' || tombol == 'U')
            return 1;
        else if (tombol == 'h' || tombol == 'H')
            return 2;
        else if (tombol == 'l' || tombol == 'L')
            return 3;
        else if (tombol == 'k' || tombol == 'K')
            return 4;
    }
}

/* ===== PILIH KELOMPOK ===== */

int pilihKelompok(void)
{
    int pilih = 0, tombol, i;
    kotak(20, 6, 40, 9);
    teksDi(22, 6, " Pilih Kelompok ");
    while (1)
    {
        for (i = 0; i < 5; i++)
        {
            gotoxy(21, 8 + i);
            if (i == pilih)
                warna(47);
            else
                warna(7);
            printf(" %d. %-33s", i + 1, namaKelompok[i]);
        }
        warna(7);
        fflush(stdout);
        tombol = getch_app();
        if (tombol == 224 || tombol == 0)
        {
            tombol = getch_app();
            if (tombol == 72)
                pilih--;
            else if (tombol == 80)
                pilih++;
            if (pilih < 0)
                pilih = 4;
            else if (pilih > 4)
                pilih = 0;
        }
        else if (tombol == 13)
            return pilih;
        else if (tombol >= '1' && tombol <= '5')
            return tombol - '1';
        else if (tombol == 27)
            return -1;
    }
}

/* DAFTAR / TABEL */

int daftar(const char *judul, const char *hint)
{
    int baris[260], nb, k, i, j, cur, top, tombol, ada, y, r, idx;
    char harga[40];
    nb = 0;
    cur = -1;
    for (k = 0; k < 5; k++)
    {
        baris[nb++] = -1 - k;
        ada = 0;
        for (i = 0; i < jumlah; i++)
            if (data[i].kelompok == k)
            {
                if (cur == -1)
                    cur = nb;
                baris[nb++] = i;
                ada = 1;
            }
        if (ada == 0)
            baris[nb++] = -11 - k;
    }
    top = 0;
    kerangka(judul, hint);
    warna(112);
    gotoxy(1, 4);
    printf(" %-4s %-24s %-32s %14s", "No", "Nama Menu", "Deskripsi", "Harga");
    warna(7);
    gotoxy(0, 21);
    printf("├");
    ulangStr("─", 78);
    printf("┤");
    while (1)
    {
        for (r = 0; r < 16; r++)
        {
            y = 5 + r;
            gotoxy(1, y);
            if (top + r >= nb)
            {
                warna(7);
                printf("%78s", "");
            }
            else
            {
                idx = baris[top + r];
                if (idx >= 0)
                {
                    formatHarga(data[idx].harga, harga);
                    if (top + r == cur)
                        warna(47);
                    else
                        warna(7);
                    printf(" %4d %-24.24s %-32.32s %14s", idx + 1, data[idx].nama, data[idx].deskripsi, harga);
                }
                else if (idx >= -5)
                {
                    warna(11);
                    printf(" %-77s", namaKelompok[-1 - idx]);
                }
                else
                {
                    warna(8);
                    printf("      %-72s", "(kosong)");
                }
            }
        }
        warna(7);
        if (cur >= 0)
        {
            idx = baris[cur];
            formatHarga(data[idx].harga, harga);
            gotoxy(2, 22);
            printf("Nama      : %-62.62s", data[idx].nama);
            gotoxy(2, 23);
            printf("Deskripsi : %-62.62s", data[idx].deskripsi);
            gotoxy(2, 24);
            printf("Kelompok  : %-12s Harga : %-14s          ", namaKelompok[data[idx].kelompok], harga);
            gotoxy(2, 25);
            printf("Item terpilih: %d dari %d   ", idx + 1, jumlah);
        }
        else
        {
            gotoxy(2, 22);
            printf("%-74s", "Belum ada data. Pilih Tambah Data di menu utama.");
            gotoxy(2, 23);
            printf("%-74s", "");
            gotoxy(2, 24);
            printf("%-74s", "");
            gotoxy(2, 25);
            printf("%-74s", "");
        }
        fflush(stdout);
        tombol = getch_app();
        if (tombol == 224 || tombol == 0)
        {
            tombol = getch_app();
            if (cur >= 0 && tombol == 72)
            {
                j = cur - 1;
                while (j >= 0 && baris[j] < 0)
                    j--;
                if (j >= 0)
                    cur = j;
            }
            else if (cur >= 0 && tombol == 80)
            {
                j = cur + 1;
                while (j < nb && baris[j] < 0)
                    j++;
                if (j < nb)
                    cur = j;
            }
            if (cur >= 0 && cur < top)
            {
                top = cur;
                if (top > 0 && baris[top - 1] < 0)
                    top--;
            }
            if (cur >= top + 16)
                top = cur - 15;
        }
        else if (tombol == 13)
        {
            if (cur >= 0)
                return baris[cur];
            return -1;
        }
        else if (tombol == 27)
            return -1;
    }
}

/* ===== FITUR ===== */

void tambahData(void)
{
    char teks[100];
    int kel, ok;
    long nilai;
    kerangka("Tambah Data", "Panah: pilih kelompok | Enter: lanjut | Esc: batal");
    if (jumlah >= 200)
    {
        pesan("Data sudah penuh (maksimal 200 item).", 12);
        return;
    }
    kel = pilihKelompok();
    if (kel == -1)
        return;
    bersih(1, 4, 78, 22);
    kotak(6, 6, 68, 13);
    teksDi(8, 6, " FORM TAMBAH DATA ");
    teksDi(9, 8, "Kelompok   :");
    teksDi(9, 10, "Nama Menu  :");
    teksDi(9, 12, "Deskripsi  :");
    teksDi(9, 14, "Harga (Rp) :");
    warna(14);
    teksDi(22, 8, namaKelompok[kel]);
    warna(7);
    do
    {
        inputDi(22, 10, 40, data[jumlah].nama);
        if (strlen(data[jumlah].nama) == 0)
            info(9, 16, "Nama menu tidak boleh kosong.", 12);
    } while (strlen(data[jumlah].nama) == 0);
    info(9, 16, "", 7);
    do
    {
        inputDi(22, 12, 50, data[jumlah].deskripsi);
        if (strlen(data[jumlah].deskripsi) == 0)
            info(9, 16, "Deskripsi tidak boleh kosong.", 12);
    } while (strlen(data[jumlah].deskripsi) == 0);
    info(9, 16, "", 7);
    do
    {
        inputDi(22, 14, 20, teks);
        nilai = ambilAngka(teks, &ok);
        if (ok == 0)
            info(9, 16, "Harga harus berupa angka.", 12);
    } while (ok == 0);
    data[jumlah].kelompok = kel;
    data[jumlah].harga = nilai;
    jumlah++;
    simpanFile();
    kerangka("Tambah Data", "Tekan sembarang tombol untuk kembali");
    pesan("Data berhasil ditambahkan.", 10);
}

void ubahData(void)
{
    int no, ok;
    char teks[100], harga[40];
    long nilai = 0;
    if (jumlah == 0)
    {
        kerangka("Ubah Data", "Tekan sembarang tombol untuk kembali");
        pesan("Belum ada data untuk diubah.", 14);
        return;
    }
    no = daftar("Ubah Data", "Panah: pilih item | Enter: ubah | Esc: batal");
    if (no == -1)
        return;
    kerangka("Ubah Data", "Kosongkan lalu tekan Enter bila tidak ingin mengubah kolom itu");
    kotak(6, 6, 68, 15);
    teksDi(8, 6, " FORM UBAH DATA ");
    teksDi(9, 8, "Kelompok   :");
    teksDi(9, 10, "Nama Menu  :");
    teksDi(9, 13, "Deskripsi  :");
    teksDi(9, 16, "Harga (Rp) :");
    warna(14);
    teksDi(22, 8, namaKelompok[data[no].kelompok]);
    warna(8);
    gotoxy(22, 11);
    printf("saat ini: %-.50s", data[no].nama);
    gotoxy(22, 14);
    printf("saat ini: %-.50s", data[no].deskripsi);
    formatHarga(data[no].harga, harga);
    gotoxy(22, 17);
    printf("saat ini: %s", harga);
    warna(7);
    inputDi(22, 10, 40, teks);
    if (strlen(teks) > 0)
        strcpy(data[no].nama, teks);
    inputDi(22, 13, 50, teks);
    if (strlen(teks) > 0)
        strcpy(data[no].deskripsi, teks);
    do
    {
        inputDi(22, 16, 20, teks);
        ok = 1;
        if (strlen(teks) > 0)
        {
            nilai = ambilAngka(teks, &ok);
            if (ok == 0)
                info(9, 19, "Harga harus berupa angka.", 12);
        }
    } while (ok == 0);
    if (strlen(teks) > 0)
        data[no].harga = nilai;
    simpanFile();
    kerangka("Ubah Data", "Tekan sembarang tombol untuk kembali");
    pesan("Data berhasil diubah.", 10);
}

void hapusData(void)
{
    int no, i;
    if (jumlah == 0)
    {
        kerangka("Hapus Data", "Tekan sembarang tombol untuk kembali");
        pesan("Belum ada data untuk dihapus.", 14);
        return;
    }
    no = daftar("Hapus Data", "Panah: pilih item | Enter: hapus | Esc: batal");
    if (no == -1)
        return;
    if (dialog("Hapus menu berikut?", data[no].nama) == 1)
    {
        for (i = no; i < jumlah - 1; i++)
            data[i] = data[i + 1];
        jumlah--;
        simpanFile();
        kerangka("Hapus Data", "Tekan sembarang tombol untuk kembali");
        pesan("Data berhasil dihapus.", 10);
    }
}

void tampilkanData(void)
{
    daftar("Tampilkan Data", "Panah atas/bawah: gulir | Enter atau Esc: kembali");
}

int main(void)
{
    int pilih;
    initTerminal();
    kursor(0);
    bacaFile();
    do
    {
        pilih = pilihMenu();
        if (pilih == 0)
            tambahData();
        else if (pilih == 1)
            ubahData();
        else if (pilih == 2)
            hapusData();
        else if (pilih == 3)
            tampilkanData();
    } while (pilih != 4);
    cleanupTerminal();
    kursor(1);
    printf("Terima kasih telah menggunakan aplikasi.\n");
    return 0;
}
