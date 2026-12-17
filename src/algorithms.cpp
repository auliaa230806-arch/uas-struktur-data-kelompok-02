#include "../include/algorithms.h"

// Membandingkan skor.
// Jika skor sama, ID yang lebih kecil dianggap lebih tinggi.
bool isHigherScore(const Participant& a, const Participant& b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }

    return a.id < b.id;
}

// Membandingkan ID
bool isSmallerId(const Participant& a, const Participant& b) {
    return a.id < b.id;
}

// ======================================================
// MAX HEAPIFY
// ======================================================
//
// Membentuk subtree menjadi Max-Heap.
// Parent harus memiliki skor >= child.
// ======================================================

void maxHeapify(Participant arr[], int n, int index) {
    int largest = index;

    int left = 2 * index + 1;
    int right = 2 * index + 2;

    // Periksa anak kiri
    if (left < n && isHigherScore(arr[left], arr[largest])) {
        largest = left;
    }

    // Periksa anak kanan
    if (right < n && isHigherScore(arr[right], arr[largest])) {
        largest = right;
    }

    // Jika root bukan yang terbesar
    if (largest != index) {
        Participant temp = arr[index];
        arr[index] = arr[largest];
        arr[largest] = temp;

        maxHeapify(arr, n, largest);
    }
}

// ======================================================
// HEAP SORT BERDASARKAN SKOR
// ======================================================

void heapSortByScore(Participant arr[], int n) {
    if (n <= 1) {
        return;
    }

    // Membentuk Max-Heap
    for (int i = n / 2 - 1; i >= 0; i--) {
        maxHeapify(arr, n, i);
    }

    // Proses sorting
    for (int i = n - 1; i > 0; i--) {

        Participant temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;

        maxHeapify(arr, i, 0);
    }
}

// ======================================================
// SORTING BERDASARKAN ID
//
// Menggunakan Insertion Sort manual.
// Digunakan agar data dapat dipakai oleh Binary Search.
// ======================================================

void sortById(Participant arr[], int n) {

    for (int i = 1; i < n; i++) {

        Participant key = arr[i];

        int j = i - 1;

        while (j >= 0 && arr[j].id > key.id) {

            arr[j + 1] = arr[j];

            j--;
        }

        arr[j + 1] = key;
    }
}

// ======================================================
// LINEAR SEARCH
// ======================================================

int linearSearchById(
    Participant arr[],
    int n,
    int id
) {

    for (int i = 0; i < n; i++) {

        if (arr[i].id == id) {
            return i;
        }
    }

    return -1;
}

// ======================================================
// BINARY SEARCH
// ======================================================

int binarySearchById(
    Participant arr[],
    int n,
    int id
) {

    int left = 0;
    int right = n - 1;

    while (left <= right) {

        int middle = left + (right - left) / 2;

        if (arr[middle].id == id) {
            return middle;
        }

        if (arr[middle].id < id) {
            left = middle + 1;
        }
        else {
            right = middle - 1;
        }
    }

    return -1;
}