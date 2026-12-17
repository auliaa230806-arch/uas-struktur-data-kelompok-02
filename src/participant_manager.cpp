#include "../include/participant_manager.h"

#include <iostream>
#include <iomanip>

using namespace std;

// ======================================================
// CONSTRUCTOR
// ======================================================

ParticipantManager::ParticipantManager() {

    count = 0;
    heapSize = 0;
}

// ======================================================
// FIND PARTICIPANT
// ======================================================

int ParticipantManager::findParticipantIndex(int id) {

    return linearSearchById(
        participants,
        count,
        id
    );
}

// ======================================================
// ADD PARTICIPANT
// ======================================================

bool ParticipantManager::addParticipant(
    int id,
    const string& name,
    const string& institution,
    double score
) {

    // Validasi kapasitas array
    if (count >= MAX_PARTICIPANTS) {
        return false;
    }

    // Validasi ID
    if (id <= 0) {
        return false;
    }

    // Validasi skor
    if (score < 0 || score > 100) {
        return false;
    }

    // Pastikan ID belum digunakan
    if (findParticipantIndex(id) != -1) {
        return false;
    }

    Participant newParticipant;

    newParticipant.id = id;
    newParticipant.name = name;
    newParticipant.institution = institution;
    newParticipant.score = score;

    // Masukkan ke array
    participants[count] = newParticipant;
    count++;

    // Masukkan juga ke Max-Heap
    heap[heapSize] = newParticipant;

    int current = heapSize;

    heapSize++;

    // Bubble Up pada Max-Heap
    while (current > 0) {

        int parent = (current - 1) / 2;

        if (!isHigherScore(heap[current], heap[parent])) {
            break;
        }

        Participant temp = heap[current];
        heap[current] = heap[parent];
        heap[parent] = temp;

        current = parent;
    }

    return true;
}

// ======================================================
// LOAD SAMPLE DATA
// ======================================================

void ParticipantManager::loadSampleData() {

    addParticipant(
        101,
        "Andi",
        "Universitas Mega Buana",
        92
    );

    addParticipant(
        102,
        "Budi",
        "Universitas Hasanuddin",
        85
    );

    addParticipant(
        103,
        "Citra",
        "Universitas Negeri Makassar",
        98
    );

    addParticipant(
        104,
        "Dian",
        "Universitas Muslim Indonesia",
        78
    );

    addParticipant(
        105,
        "Eka",
        "Universitas Mega Buana",
        88
    );

    addParticipant(
        106,
        "Fajar",
        "Universitas Hasanuddin",
        95
    );

    addParticipant(
        107,
        "Gita",
        "Universitas Negeri Makassar",
        82
    );

    addParticipant(
        108,
        "Hendra",
        "Universitas Muslim Indonesia",
        90
    );
}

// ======================================================
// DISPLAY ALL PARTICIPANTS
// ======================================================

void ParticipantManager::displayParticipants() {

    if (count == 0) {

        cout << "\nData peserta masih kosong.\n";

        return;
    }

    cout << "\n";
    cout << "==============================================================\n";
    cout << "                     DATA PESERTA\n";
    cout << "==============================================================\n";

    cout << left
         << setw(8) << "ID"
         << setw(20) << "Nama"
         << setw(30) << "Instansi"
         << setw(10) << "Skor"
         << "\n";

    cout << "--------------------------------------------------------------\n";

    for (int i = 0; i < count; i++) {

        cout << left
             << setw(8) << participants[i].id
             << setw(20) << participants[i].name
             << setw(30) << participants[i].institution
             << setw(10) << fixed << setprecision(2)
             << participants[i].score
             << "\n";
    }

    cout << "==============================================================\n";
}

// ======================================================
// UPDATE SCORE
// ======================================================

bool ParticipantManager::updateScore(
    int id,
    double newScore
) {

    if (newScore < 0 || newScore > 100) {
        return false;
    }

    int index = findParticipantIndex(id);

    if (index == -1) {
        return false;
    }

    participants[index].score = newScore;

    // Karena skor berubah, heap harus dibangun ulang
    rebuildHeap();

    return true;
}

// ======================================================
// DELETE PARTICIPANT
// ======================================================

bool ParticipantManager::deleteParticipant(int id) {

    int index = findParticipantIndex(id);

    if (index == -1) {
        return false;
    }

    // Geser data ke kiri
    for (int i = index; i < count - 1; i++) {

        participants[i] = participants[i + 1];
    }

    count--;

    // Bangun ulang heap
    rebuildHeap();

    return true;
}

// ======================================================
// REBUILD HEAP
// ======================================================

void ParticipantManager::rebuildHeap() {

    heapSize = 0;

    // Copy array ke heap
    for (int i = 0; i < count; i++) {

        heap[heapSize] = participants[i];

        int current = heapSize;

        heapSize++;

        // Bubble Up
        while (current > 0) {

            int parent = (current - 1) / 2;

            if (!isHigherScore(
                    heap[current],
                    heap[parent])) {

                break;
            }

            Participant temp = heap[current];

            heap[current] = heap[parent];

            heap[parent] = temp;

            current = parent;
        }
    }
}

// ======================================================
// HEAPIFY DOWN
// ======================================================

void ParticipantManager::heapifyDown(int index) {

    while (true) {

        int largest = index;

        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (
            left < heapSize &&
            isHigherScore(heap[left], heap[largest])
        ) {

            largest = left;
        }

        if (
            right < heapSize &&
            isHigherScore(heap[right], heap[largest])
        ) {

            largest = right;
        }

        if (largest == index) {
            break;
        }

        Participant temp = heap[index];

        heap[index] = heap[largest];

        heap[largest] = temp;

        index = largest;
    }
}

// ======================================================
// REMOVE MAX
// ======================================================

Participant ParticipantManager::removeMax() {

    Participant result = heap[0];

    heap[0] = heap[heapSize - 1];

    heapSize--;

    if (heapSize > 0) {
        heapifyDown(0);
    }

    return result;
}

// ======================================================
// DISPLAY RANKING
// ======================================================

void ParticipantManager::displayRanking() {

    if (count == 0) {

        cout << "\nData peserta masih kosong.\n";

        return;
    }

    // Buat salinan heap agar heap asli tidak rusak
    Participant tempHeap[MAX_PARTICIPANTS];

    int tempSize = heapSize;

    for (int i = 0; i < heapSize; i++) {

        tempHeap[i] = heap[i];
    }

    cout << "\n";
    cout << "==============================================================\n";
    cout << "                    RANKING PESERTA\n";
    cout << "                  MENGGUNAKAN MAX-HEAP\n";
    cout << "==============================================================\n";

    cout << left
         << setw(8) << "Rank"
         << setw(8) << "ID"
         << setw(20) << "Nama"
         << setw(30) << "Instansi"
         << setw(10) << "Skor"
         << "\n";

    cout << "--------------------------------------------------------------\n";

    int rank = 1;

    while (tempSize > 0) {

        Participant highest = tempHeap[0];

        tempHeap[0] = tempHeap[tempSize - 1];

        tempSize--;

        // Heapify temporary heap
        int index = 0;

        while (true) {

            int largest = index;

            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (
                left < tempSize &&
                isHigherScore(
                    tempHeap[left],
                    tempHeap[largest]
                )
            ) {

                largest = left;
            }

            if (
                right < tempSize &&
                isHigherScore(
                    tempHeap[right],
                    tempHeap[largest]
                )
            ) {

                largest = right;
            }

            if (largest == index) {
                break;
            }

            Participant temp = tempHeap[index];

            tempHeap[index] = tempHeap[largest];

            tempHeap[largest] = temp;

            index = largest;
        }

        cout << left
             << setw(8) << rank
             << setw(8) << highest.id
             << setw(20) << highest.name
             << setw(30) << highest.institution
             << setw(10) << fixed << setprecision(2)
             << highest.score
             << "\n";

        rank++;
    }

    cout << "==============================================================\n";
}

// ======================================================
// SEARCH PARTICIPANT
// ======================================================

void ParticipantManager::searchParticipant() {

    if (count == 0) {

        cout << "\nData peserta masih kosong.\n";

        return;
    }

    int id;

    cout << "\nMasukkan ID peserta: ";
    cin >> id;

    if (cin.fail()) {

        cin.clear();

        cin.ignore(10000, '\n');

        cout << "Input ID harus berupa angka.\n";

        return;
    }

    cin.ignore(10000, '\n');

    // Linear Search
    int linearIndex =
        linearSearchById(
            participants,
            count,
            id
        );

    if (linearIndex == -1) {

        cout << "\nPeserta dengan ID "
             << id
             << " tidak ditemukan.\n";

        return;
    }

    // Salin data untuk Binary Search
    Participant sortedData[MAX_PARTICIPANTS];

    for (int i = 0; i < count; i++) {

        sortedData[i] = participants[i];
    }

    // Sorting ID secara manual
    sortById(sortedData, count);

    // Binary Search
    int binaryIndex =
        binarySearchById(
            sortedData,
            count,
            id
        );

    cout << "\n==============================================================\n";
    cout << "                    HASIL PENCARIAN\n";
    cout << "==============================================================\n";

    cout << "Linear Search : Ditemukan pada indeks "
         << linearIndex
         << "\n";

    cout << "Binary Search : Ditemukan pada indeks "
         << binaryIndex
         << " setelah data diurutkan berdasarkan ID.\n";

    cout << "\nDetail Peserta\n";
    cout << "ID        : " << sortedData[binaryIndex].id << "\n";
    cout << "Nama      : " << sortedData[binaryIndex].name << "\n";
    cout << "Instansi  : " << sortedData[binaryIndex].institution << "\n";
    cout << "Skor      : "
         << fixed
         << setprecision(2)
         << sortedData[binaryIndex].score
         << "\n";

    cout << "==============================================================\n";
}

// ======================================================
// DISPLAY SORTED DATA
// ======================================================

void ParticipantManager::displaySortedData() {

    if (count == 0) {

        cout << "\nData peserta masih kosong.\n";

        return;
    }

    Participant sortedData[MAX_PARTICIPANTS];

    for (int i = 0; i < count; i++) {

        sortedData[i] = participants[i];
    }

    // Heap Sort manual
    heapSortByScore(
        sortedData,
        count
    );

    cout << "\n";
    cout << "==============================================================\n";
    cout << "                  HASIL HEAP SORT\n";
    cout << "==============================================================\n";

    cout << left
         << setw(8) << "No"
         << setw(8) << "ID"
         << setw(20) << "Nama"
         << setw(30) << "Instansi"
         << setw(10) << "Skor"
         << "\n";

    cout << "--------------------------------------------------------------\n";

    // Heap Sort menghasilkan urutan ascending.
    // Ditampilkan dari belakang agar ranking tertinggi berada di atas.

    int no = 1;

    for (int i = count - 1; i >= 0; i--) {

        cout << left
             << setw(8) << no
             << setw(8) << sortedData[i].id
             << setw(20) << sortedData[i].name
             << setw(30) << sortedData[i].institution
             << setw(10) << fixed << setprecision(2)
             << sortedData[i].score
             << "\n";

        no++;
    }

    cout << "==============================================================\n";
}

// ======================================================
// GET COUNT
// ======================================================

int ParticipantManager::getCount() const {

    return count;
}