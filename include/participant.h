#ifndef PARTICIPANT_H
#define PARTICIPANT_H

#include <string>

using namespace std;

// Struktur data peserta kompetisi
struct Participant {
    int id;
    string name;
    string institution;
    double score;
};

#endif