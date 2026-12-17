#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "participant.h"

// Kapasitas maksimum array
const int MAX_PARTICIPANTS = 100;

// Membandingkan dua peserta berdasarkan skor
bool isHigherScore(const Participant& a, const Participant& b);

// Membandingkan dua peserta berdasarkan ID
bool isSmallerId(const Participant& a, const Participant& b);

// Heapify untuk Max-Heap
void maxHeapify(Participant arr[], int n, int index);

// Heap Sort berdasarkan skor
void heapSortByScore(Participant arr[], int n);

// Sorting berdasarkan ID untuk Binary Search
void sortById(Participant arr[], int n);

// Linear Search berdasarkan ID
int linearSearchById(
    Participant arr[],
    int n,
    int id
);

// Binary Search berdasarkan ID
int binarySearchById(
    Participant arr[],
    int n,
    int id
);

#endif