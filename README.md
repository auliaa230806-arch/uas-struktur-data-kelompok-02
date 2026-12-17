# SISTEM PERINGKAT PESERTA KOMPETISI

## UAS Struktur Data — SI23110

**Kelompok 02**

## Deskripsi

Sistem Peringkat Peserta Kompetisi merupakan aplikasi berbasis C++ Command Line Interface (CLI) yang digunakan untuk mengelola data peserta kompetisi dan menghasilkan peringkat berdasarkan skor.

Aplikasi ini dibuat untuk menerapkan konsep struktur data Array dan Max-Heap serta algoritma searching dan sorting yang diimplementasikan secara manual.

## Struktur Data

### 1. Array

Array digunakan sebagai tempat penyimpanan utama data peserta.

### 2. Max-Heap

Max-Heap digunakan untuk mengelola peserta berdasarkan skor tertinggi sehingga peserta dengan skor terbesar berada pada root heap.

## Algoritma

Algoritma yang digunakan:

- Linear Search
- Binary Search
- Heap Sort
- Max-Heapify
- Heap Insert
- Heap Delete

## Fitur

1. Tambah peserta
2. Tampilkan peserta
3. Cari peserta
4. Ubah skor peserta
5. Hapus peserta
6. Tampilkan ranking menggunakan Max-Heap
7. Tampilkan ranking menggunakan Heap Sort
8. Validasi input
9. Penanganan array penuh
10. Penanganan data kosong

## Teknologi

- Bahasa: C++
- Antarmuka: Command Line Interface
- Compiler: g++
- Repository: GitHub

## Persyaratan

Program membutuhkan compiler C++ yang mendukung minimal C++11.

Contoh compiler:

- GCC / g++
- MinGW
- Dev-C++
- Visual Studio Code dengan extension C/C++

## Struktur Repository

```text
uas-struktur-data-kelompok-02/
│
├── src/
├── include/
├── data/
├── tests/
├── docs/
├── assets/
├── README.md
└── .gitignore
```

## Cara Kompilasi

Dari folder repository jalankan:

```bash
g++ -std=c++11 src/main.cpp src/algorithms.cpp src/participant_manager.cpp -Iinclude -o program
```

Kemudian jalankan:

### Windows

```bash
program.exe
```

atau:

```bash
.\program.exe
```

### Linux / macOS

```bash
./program
```

## Data Contoh

Program menyediakan 8 data peserta contoh yang langsung dimuat ketika aplikasi dijalankan.

## Pengujian

Skenario pengujian tersedia pada:

```text
tests/test-scenarios.md
```

Pengujian mencakup:

- Tambah data
- Tampilan data
- Searching
- Sorting
- Update
- Delete
- Input tidak valid
- Skor di luar rentang
- ID duplikat
- Kondisi data kosong

## Dokumentasi

Dokumentasi proyek tersedia pada folder:

```text
docs/
```

yang berisi laporan dan bahan presentasi.

## Catatan Akademik

Proyek dikembangkan untuk memenuhi UAS mata kuliah Struktur Data SI23110.

Referensi, kode pihak ketiga, maupun penggunaan AI generatif akan dicantumkan secara transparan sesuai ketentuan tugas.

## Anggota Kelompok

| No | Nama | NIM | Kontribusi |
|---|---|---|---|
| 1 | Nama Anggota 1 | NIM | - |
| 2 | Nama Anggota 2 | NIM | - |
| 3 | Nama Anggota 3 | NIM | - |
| 4 | Nama Anggota 4 | NIM | - |
| 5 | Nama Anggota 5 | NIM | - |

## Repository

URL GitHub:

```text
https://github.com/USERNAME/uas-struktur-data-kelompok-02
```