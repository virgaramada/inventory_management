# Spesifikasi Perangkat Lunak (SPEC.md)
**Nama Proyek:** Sistem Manajemen Inventory Toko Perlengkapan Bayi  
**Bahasa Pemrograman:** C (Standar C11)  
**Penyimpanan Data:** File Teks (`inventory.txt`)  
**Tanggal:** 22 Desember 2026  

---

## 1. Tujuan & Ruang Lingkup
Aplikasi ini dirancang untuk mempermudah operasional toko perlengkapan bayi dalam mengelola daftar produk yang dijual melalui antarmuka berbasis konsol (CLI). Ruang lingkup sistem mencakup pencatatan produk baru, pembaruan informasi produk, penghapusan produk yang sudah tidak dijual, penampilan seluruh inventori dalam format tabel, serta penyimpanan data secara otomatis ke file teks lokal.

---

## 2. Spesifikasi Fungsional (Functional Requirements)

| ID | Nama Fitur | Deskripsi Kebutuhan | Kriteria Penerimaan (Acceptance Criteria) |
| :--- | :--- | :--- | :--- |
| **FR-01** | **Navigasi Menu Utama Interaktif** | Sistem menampilkan 5 menu utama: `(T)ambah Data`, `(U)bah Data`, `(H)apus Data`, `Tampi(l)kan Data`, dan `(K)eluar`. | Pengguna dapat menggeser sorotan menu menggunakan tombol **Panah Atas (`↑`) / Panah Bawah (`↓`)** dan memilih dengan **Enter**, atau menekan tombol shortcut huruf (`T`, `U`, `H`, `L`, `K`) baik huruf besar maupun kecil. |
| **FR-02** | **Kategorisasi Produk Baku** | Produk dikelompokkan ke dalam 5 kategori tetap: `Baju`, `Diapers`, `Maternity`, `Mainan`, dan `Asesories`. | Pengguna memilih kategori melalui nomor indeks `1–5`. Input di luar rentang ditolak dengan pesan validasi tanpa menghentikan aplikasi. |
| **FR-03** | **Tambah Data (`T`)** | Menambahkan item perlengkapan bayi baru ke dalam inventori. | Sistem meminta input kelompok, nama item, deskripsi, dan harga (`>= 0`). Setelah valid, data ditambahkan ke memori dan langsung disimpan ke `inventory.txt`. |
| **FR-04** | **Tampilkan Data (`L`)** | Menampilkan seluruh item inventori secara keseluruhan. | Sistem menampilkan tabel berkolom (`No`, `Kelompok`, `Nama Item`, `Deskripsi`, `Harga (Rp)`) yang rapi. Jika kosong, sistem menampilkan pesan bahwa inventori masih kosong. |
| **FR-05** | **Ubah Data (`U`)** | Memperbarui data item yang sudah tersimpan berdasarkan nomor urut. | Pengguna dapat mengganti kelompok, nama, deskripsi, atau harga. Menekan **Enter** pada kolom teks atau mengisi `-1` pada harga akan mempertahankan nilai sebelumnya. Perubahan langsung disimpan ke `inventory.txt`. |
| **FR-06** | **Hapus Data (`H`)** | Menghapus item yang sudah tidak dijual berdasarkan nomor urut. | Item dihapus dari array memori, elemen setelahnya digeser maju, `jumlahItem` berkurang 1, dan file `inventory.txt` diperbarui seketika. |
| **FR-07** | **Persistensi & Pemulihan Data** | Menyimpan dan memuat ulang data inventori secara otomatis. | Saat aplikasi dijalankan, data dari `inventory.txt` otomatis dimuat ke memori. Jika file belum tersedia, aplikasi tetap berjalan normal dengan daftar kosong dan membuat file saat penyimpanan pertama. |

---

## 3. Spesifikasi Arsitektur Modul

Aplikasi dibagi menjadi 3 unit kompilasi utama sesuai `Makefile`:

1. **`inventory.h`**
   * Mendefinisikan konstanta global (`MAX_ITEMS = 100`, `FILE_NAME = "inventory.txt"`, serta kode tombol `KEY_UP`, `KEY_DOWN`, `KEY_ENTER`).
   * Mendefinisikan tipe data terstruktur `ItemBayi`.
   * Mendeklarasikan antarmuka fungsi publik untuk terminal, file I/O, dan operasi CRUD.
2. **`inventory.c`**
   * Mengenkapsulasi state internal (`daftarItem` dan `jumlahItem` dengan modifier `static`).
   * Mengimplementasikan abstraksi pembacaan tombol lintas OS (`bacaTombol()`).
   * Mengimplementasikan operasi baca/tulis file (`muatDataDariFile()`, `simpanDataKeFile()`) dan logika CRUD (`tambahData()`, `ubahData()`, `hapusData()`, `tampilkanData()`).
3. **`main.c`**
   * Bertanggung jawab atas siklus hidup utama aplikasi (*event loop*), rendering visual sorotan menu, dan pemetaan input pengguna ke fungsi di `inventory.c`.

---

## 4. Spesifikasi Struktur Data & Skema File

### 4.1 Struktur Data Memori (`ItemBayi`)
```c
typedef struct {
    char kelompok[30];   // Kategori produk (maks. 29 karakter)
    char nama[60];       // Nama item perlengkapan bayi (maks. 59 karakter)
    char deskripsi[120]; // Keterangan/spesifikasi item (maks. 119 karakter)
    double harga;        // Harga jual dalam Rupiah (bilangan non-negatif)
} ItemBayi;
```

### 4.2 Skema Penyimpanan File Teks (`inventory.txt`)
* **Format:** Plain Text (UTF-8 / ASCII), satu baris mewakili satu record item.
* **Delimiter:** Karakter pipa (`|`) untuk memisahkan atribut agar aman terhadap karakter spasi dan tanda baca koma.
* **Pola Baris:** `<kelompok>|<nama>|<deskripsi>|<harga>\n`
* **Contoh Data Valid:**
```text
Baju|Jumper Bayi Katun|Bahan katun organik lembut ukuran 0-6 bulan|65000
Diapers|Popok Perekat NB Isi 44|Daya serap tinggi untuk bayi baru lahir|72000
Maternity|Bantal Menyusui Ergonomis|Menopang posisi bayi saat menyusui|145000
Mainan|Mainan Kerincingan Bayi|Plastik bebas BPA aman digigit|35000
Asesories|Topi Rajut Bayi Hangat|Cocok untuk bayi usia 0-12 bulan|28000
```

---

## 5. Spesifikasi Non-Fungsional & Batasan Sistem

* **Kompatibilitas Platform:** Mendukung macOS, Linux (POSIX terminal menggunakan `<termios.h>`), dan Windows (menggunakan `<conio.h>`).
* **Dependensi Eksternal:** Nol dependensi pihak ketiga (*zero external dependencies*); hanya menggunakan pustaka standar C (`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`) dan API sistem operasi bawaan.
* **Kapasitas Penyimpanan:** Maksimum `100` item (`MAX_ITEMS`) dalam alokasi array statis.
* **Integritas & Keamanan Input:**
  * Pembacaan string dibatasi sesuai ukuran buffer menggunakan `fgets()` untuk mencegah *buffer overflow*.
  * Pembersihan sisa karakter *newline* di `stdin` dilakukan setelah setiap pembacaan input numerik (`scanf`).
  * Karakter pemisah `|` tidak disarankan digunakan dalam input nama atau deskripsi karena berfungsi sebagai delimiter kolom pada file teks.
