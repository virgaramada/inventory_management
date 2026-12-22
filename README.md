# Sistem Manajemen Inventory Toko Perlengkapan Bayi

[![C/C++ CI](https://github.com/virgaramada/inventory_management/actions/workflows/c-cpp.yml/badge.svg)](https://github.com/virgaramada/inventory_management/actions/workflows/c-cpp.yml)

Aplikasi berbasis konsol (CLI) dalam bahasa **C (C11)** untuk mengelola daftar inventori toko perlengkapan bayi secara mudah, ringan, dan persisten menggunakan penyimpanan file teks (`inventory.txt`).

---

## Fitur Utama

* **Navigasi Menu Interaktif Ganda**: Mendukung navigasi sorotan menggunakan **tombol panah Atas/Bawah + Enter** maupun **tombol pintasan (*shortcut*)** huruf (`T`, `U`, `H`, `L`, `K`).
* **Manajemen CRUD Lengkap**:
  * `(T)ambah Data`: Menambahkan produk baru ke dalam daftar inventori.
  * `(U)bah Data`: Memperbarui informasi kategori, nama, deskripsi, atau harga produk yang sudah ada.
  * `(H)apus Data`: Menghapus produk yang sudah tidak dijual dari daftar.
  * `Tampi(l)kan Data`: Menampilkan seluruh daftar inventori dalam format tabel terstruktur.
  * `(K)eluar`: Menutup aplikasi dengan aman.
* **Kategorisasi Produk Baku**: Mengelompokkan item ke dalam 5 kategori tetap: **Baju**, **Diapers**, **Maternity**, **Mainan**, dan **Asesories**.
* **Penyimpanan Permanen Otomatis**: Setiap perubahan data langsung disinkronkan ke file `inventory.txt` dengan pemisah kolom pipa (`|`).
* **Lintas Platform**: Berjalan langsung di macOS, Linux, maupun Windows tanpa memerlukan *library* eksternal tambahan.

---

## Struktur Proyek

```text
inventory_bayi/
├── inventory.h                                # Header file (definisi struct, konstanta, prototipe fungsi)
├── inventory.c                                # Implementasi logika bisnis, CRUD, file I/O, dan input keyboard
├── main.c                                     # Entry point aplikasi dan perulangan menu interaktif
├── Makefile                                   # Skrip otomasi kompilasi proyek
├── README.md                                  # Dokumentasi penggunaan proyek
└── docs/adr/ADR-dan-Spesifikasi-Inventory-Bayi.md      # Dokumen keputusan arsitektur & spesifikasi teknis
```

---

## Prasyarat Sistem

* **Compiler C**: `clang` (bawaan macOS) atau `gcc` (Linux / Windows MinGW) yang mendukung standar **C11**.
* **Build Tool**: `make` (opsional, direkomendasikan untuk kemudahan kompilasi).

---

## Cara Kompilasi & Menjalankan

### Menggunakan `Makefile` (Direkomendasikan)

Buka terminal pada direktori proyek, lalu jalankan perintah berikut:

* **Kompilasi proyek:**
  ```bash
  make
  ```
* **Kompilasi sekaligus menjalankan aplikasi:**
  ```bash
  make run
  ```
* **Membersihkan file hasil kompilasi (`.o` dan binary):**
  ```bash
  make clean
  ```

### Kompilasi Manual Tanpa `make`

* **macOS / Linux:**
  ```bash
  clang -Wall -Wextra -std=c11 main.c inventory.c -o inventory_bayi
  ./inventory_bayi
  ```
* **Windows (MinGW):**
  ```bash
  gcc -Wall -Wextra -std=c11 main.c inventory.c -o inventory_bayi.exe
  inventory_bayi.exe
  ```

---

## Panduan Penggunaan

1. Jalankan aplikasi melalui terminal.
2. Gunakan tombol **Panah Atas (`↑`) / Panah Bawah (`↓`)** untuk menggeser sorotan menu, lalu tekan **Enter** untuk memilih.
3. Sebagai alternatif cepat, tekan langsung huruf yang berada di dalam tanda kurung pada menu utama:
   * **`T`** — Tambah Data
   * **`U`** — Ubah Data
   * **`H`** — Hapus Data
   * **`L`** — Tampilkan Data
   * **`K`** — Keluar
4. Saat mengubah data (`U`), tekan **Enter** langsung pada kolom teks atau masukkan **`-1`** pada kolom harga jika tidak ingin mengubah nilai sebelumnya.

---

## Format File Data (`inventory.txt`)

Data inventori disimpan secara otomatis di direktori yang sama dengan aplikasi dalam format teks *pipe-delimited*:

```text
Baju|Setelan Piyama Bayi|Katun organik lembut ukuran 6-12 bulan|85000
Diapers|Popok Perekat NB Isi 44|Daya serap tinggi untuk bayi baru lahir|72000
Mainan|Mainan Kerincingan Bayi|Bahan plastik bebas BPA aman digigit|35000
```

> **Catatan:** Hindari penggunaan karakter pipa (`|`) pada input nama atau deskripsi produk agar format kolom tetap terjaga saat file dibaca ulang.
