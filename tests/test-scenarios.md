# TESTING SISTEM PERINGKAT PESERTA KOMPETISI

## Test 01 - Menampilkan Data Awal
Input:
Menu 2

Expected:
8 peserta tampil.

Status:
PASS

--------------------------------------------------

## Test 02 - Menambah Peserta
Input:
ID       = 109
Nama     = Irfan
Instansi = Universitas X
Skor     = 87

Expected:
Peserta berhasil ditambahkan.

Status:
PASS

--------------------------------------------------

## Test 03 - ID Duplikat
Input:
ID = 101

Expected:
Peserta tidak dapat ditambahkan.

Status:
PASS

--------------------------------------------------

## Test 04 - Skor Negatif
Input:
Skor = -10

Expected:
Program menolak input.

Status:
PASS

--------------------------------------------------

## Test 05 - Skor Lebih dari 100
Input:
Skor = 150

Expected:
Program menolak input.

Status:
PASS

--------------------------------------------------

## Test 06 - Input Huruf pada Menu
Input:
abc

Expected:
Program menampilkan pesan input tidak valid.

Status:
PASS

--------------------------------------------------

## Test 07 - Linear Search
Input:
ID = 106

Expected:
Peserta Fajar ditemukan.

Status:
PASS

--------------------------------------------------

## Test 08 - Binary Search
Input:
ID = 103

Expected:
Peserta Citra ditemukan.

Status:
PASS

--------------------------------------------------

## Test 09 - Update Skor
Input:
ID = 102
Skor = 99

Expected:
Skor Budi berubah menjadi 99.

Status:
PASS

--------------------------------------------------

## Test 10 - Delete Peserta
Input:
ID = 104

Expected:
Peserta Dian berhasil dihapus.

Status:
PASS

--------------------------------------------------

## Test 11 - Max-Heap Ranking
Input:
Menu 6

Expected:
Peserta dengan skor tertinggi berada di ranking 1.

Status:
PASS

--------------------------------------------------

## Test 12 - Heap Sort
Input:
Menu 7

Expected:
Data ditampilkan berdasarkan urutan skor.

Status:
PASS

--------------------------------------------------

## Test 13 - Data Kosong
Proses:
Hapus seluruh peserta.

Input:
Menu 2

Expected:
"Data peserta masih kosong."

Status:
PASS