# Architecture Decision Record (ADR) & Spesifikasi Perangkat Lunak
**Proyek:** Sistem Manajemen Inventory Toko Perlengkapan Bayi (Bahasa C)  
**Tanggal:** 22 Desember 2026  

---

## Bagian 1: Architecture Decision Records (ADR)

### ADR-001: Penggunaan Bahasa C Standar (C11) dan Modularisasi Kode
* **Status:** Diterima (Accepted)
* **Konteks:** Aplikasi manajemen inventori harus ringan, berjalan langsung di terminal/konsol tanpa dependensi *runtime* eksternal yang berat, serta mudah dikompilasi dan dipelihara.
* **Keputusan:** Menggunakan bahasa C standar C11 dengan pemisahan struktur kode menjadi tiga file utama (`inventory.h`, `inventory.c`, dan `main.c`) yang diorkestrasi oleh `Makefile`.
* **Konsekuensi:**
  * *Positif:* Eksekusi sangat cepat, jejak memori (*memory footprint*) minimal, serta pemisahan tegas antara antarmuka menu (`main.c`) dan logika bisnis/penyimpanan (`inventory.c`).
  * *Negatif:* Manajemen string dan validasi *input buffer* harus ditangani secara manual untuk mencegah *buffer overflow*.

### ADR-002: Penyimpanan Data Persisten Berbasis File Teks Delimited (`|`)
* **Status:** Diterima (Accepted)
* **Konteks:** Sistem membutuhkan penyimpanan data permanen dalam bentuk file teks yang mudah dibaca manusia (*human-readable*) tanpa instalasi mesin database (seperti SQLite atau MySQL).
* **Keputusan:** Menyimpan seluruh record ke dalam file `inventory.txt` dengan format satu baris per item menggunakan karakter pipa (`|`) sebagai pemisah kolom (*delimiter*): `kelompok|nama|deskripsi|harga`.
* **Konsekuensi:**
  * *Positif:* Aman terhadap spasi maupun tanda koma di dalam nama produk dan deskripsi; mudah di-parsing menggunakan `strtok()`.
  * *Negatif:* Input pengguna tidak boleh mengandung karakter `|` agar tidak merusak struktur kolom saat proses pembacaan ulang file.

### ADR-003: Penanganan Input Keyboard Lintas Platform tanpa Library Eksternal
* **Status:** Diterima (Accepted)
* **Konteks:** Pengguna harus dapat menavigasi menu utama menggunakan tombol panah (`UP`/`DOWN` + `ENTER`) maupun *shortcut* huruf (`T`, `U`, `H`, `L`, `K`) tanpa ketergantungan pada *library* pihak ketiga seperti `ncurses` yang memerlukan instalasi tambahan pada sistem tertentu.
* **Keputusan:** Mengimplementasikan abstraksi pembacaan tombol `bacaTombol()` menggunakan kompilasi bersyarat (`#ifdef _WIN32`): memakai `_getch()` dari `<conio.h>` untuk Windows dan manipulasi mode terminal *non-canonical* melalui `<termios.h>` untuk macOS/Linux.
* **Konsekuensi:**
  * *Positif:* Aplikasi dapat dikompilasi langsung menggunakan compiler bawaan OS (`clang`/`gcc` atau MinGW) tanpa konfigurasi linker tambahan.
  * *Negatif:* Kode pembacaan tombol memiliki dua jalur implementasi spesifik OS yang harus dijaga konsistensinya.

### ADR-004: Strategi Sinkronisasi Data *Write-Through*
* **Status:** Diterima (Accepted)
* **Konteks:** Toko perlengkapan bayi membutuhkan jaminan bahwa data tidak hilang jika aplikasi ditutup mendadak atau terjadi mati listrik.
* **Keputusan:** Menerapkan mekanisme *write-through* sederhana: seluruh data dimuat ke array di memori saat aplikasi dimulai (`muatDataDariFile`), dan setiap operasi mutasi data (`Tambah`, `Ubah`, `Hapus`) langsung menulis ulang seluruh isi array ke `inventory.txt` (`simpanDataKeFile`).
* **Konsekuensi:**
  * *Positif:* Konsistensi data antara memori dan disk selalu terjaga secara *real-time*.
  * *Negatif:* Kurang optimal jika skala data mencapai puluhan ribu baris, namun sangat memadai untuk batas kapasitas aplikasi saat ini (`MAX_ITEMS = 100`).

---

## Bagian 2: Spesifikasi Perangkat Lunak

### 1. Spesifikasi Fungsional (Functional Requirements)

| Kode | Fitur | Deskripsi Kebutuhan |
| :--- | :--- | :--- |
| **FR-01** | **Navigasi Menu Ganda** | Pengguna dapat memilih 5 menu utama (`(T)ambah Data`, `(U)bah Data`, `(H)apus Data`, `Tampi(l)kan Data`, `(K)eluar`) menggunakan panah Atas/Bawah + Enter atau menekan huruf *shortcut* (tidak *case-sensitive*). |
| **FR-02** | **Kategorisasi Baku** | Setiap item wajib dikelompokkan ke dalam salah satu dari 5 kategori tetap: `Baju`, `Diapers`, `Maternity`, `Mainan`, atau `Asesories`. |
| **FR-03** | **Tambah Data (`T`)** | Sistem menerima input pilihan kelompok, nama item, deskripsi, dan harga (numerik >= 0), lalu menyimpannya ke memori dan `inventory.txt`. |
| **FR-04** | **Tampilkan Data (`L`)** | Sistem menampilkan seluruh daftar item dalam format tabel rapi yang memuat nomor urut, kelompok, nama item, deskripsi, dan harga. |
| **FR-05** | **Ubah Data (`U`)** | Pengguna memilih item berdasarkan nomor urut dari daftar. Pengguna dapat memperbarui kelompok, nama, deskripsi, maupun harga, atau mempertahankan nilai lama dengan menekan Enter / memasukkan `-1` untuk harga. |
| **FR-06** | **Hapus Data (`H`)** | Pengguna memilih nomor urut item yang sudah tidak dijual. Sistem menghapus item tersebut dari array, menggeser indeks berikutnya, dan memperbarui `inventory.txt`. |
| **FR-07** | **Persistensi Otomatis** | Saat aplikasi dijalankan, sistem otomatis memuat data dari `inventory.txt` jika file tersedia, atau memulai dengan daftar kosong jika file belum ada. |

### 2. Spesifikasi Struktur Data & File

#### Struktur Data Memori (`ItemBayi`)
```c
typedef struct {
    char kelompok[30];   // Maksimal 29 karakter + null terminator
    char nama[60];       // Maksimal 59 karakter + null terminator
    char deskripsi[120]; // Maksimal 119 karakter + null terminator
    double harga;        // Nilai mata uang Rupiah (>= 0)
} ItemBayi;
```

#### Skema File Teks (`inventory.txt`)
* **Encoding:** UTF-8 / ASCII Plain Text
* **Format Baris:** `<kelompok>|<nama>|<deskripsi>|<harga>\n`
* **Contoh Isi File:**
```text
Baju|Setelan Piyama Bayi|Katun organik lembut ukuran 6-12 bulan|85000
Diapers|Popok Perekat NB Isi 44|Daya serap tinggi untuk bayi baru lahir|72000
Mainan|Mainan Kerincingan Bayi|Bahan plastik bebas BPA aman digigit|35000
```

### 3. Spesifikasi Non-Fungsional & Batasan Sistem
* **Kapasitas Maksimum:** Dibatasi hingga `100` item (`MAX_ITEMS`) dalam alokasi memori statis.
* **Kompatibilitas OS:** Mendukung macOS, Linux (POSIX terminal), dan Windows (Command Prompt / PowerShell).
* **Keamanan Input:** Menggunakan `fgets()` dengan pembersihan karakter *newline* (`\r\n`) untuk mencegah *buffer overflow* pada input string, serta pembersihan `stdin` setelah pembacaan angka (`scanf`).
