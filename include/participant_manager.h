#ifndef PARTICIPANT_MANAGER_H
#define PARTICIPANT_MANAGER_H

#include "participant.h"
#include "algorithms.h"

class ParticipantManager {

private:

    // ==================================================
    // ARRAY MANUAL
    // ==================================================

    Participant participants[MAX_PARTICIPANTS];

    int count;

    // ==================================================
    // MAX HEAP MANUAL
    // ==================================================

    Participant heap[MAX_PARTICIPANTS];

    int heapSize;

    // Mengembalikan posisi peserta berdasarkan ID
    int findParticipantIndex(int id);

    // Membangun ulang Max-Heap
    void rebuildHeap();

    // Heapify khusus untuk heap ranking
    void heapifyDown(int index);

    // Menghapus root dari heap
    Participant removeMax();

public:

    ParticipantManager();

    // Memasukkan data contoh
    void loadSampleData();

    // CRUD
    bool addParticipant(
        int id,
        const string& name,
        const string& institution,
        double score
    );

    void displayParticipants();

    bool updateScore(
        int id,
        double newScore
    );

    bool deleteParticipant(int id);

    // Searching
    void searchParticipant();

    // Ranking
    void displayRanking();

    // Sorting
    void displaySortedData();

    // Getter
    int getCount() const;
};

#endif