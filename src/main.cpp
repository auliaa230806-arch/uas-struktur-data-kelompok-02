#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

#include "../include/participant_manager.h"

using namespace std;

// ======================================================
// FUNGSI MEMBERSIHKAN INPUT
// ======================================================

void clearInput() {

    cin.clear();

    cin.ignore(
        numeric_limits<streamsize>::max(),
        '\n'
    );
}

// ======================================================
// INPUT INTEGER VALID
// ======================================================

int inputInteger(const string& message) {

    int value;

    while (true) {

        cout << message;

        cin >> value;

        if (!cin.fail()) {

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            return value;
        }

        cout << "Input tidak valid. Masukkan angka.\n";

        clearInput();
    }
}

// ======================================================
// INPUT DOUBLE VALID
// ======================================================

double inputDouble(const string& message) {

    double value;

    while (true) {

        cout << message;

        cin >> value;

        if (!cin.fail()) {

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            return value;
        }

        cout << "Input tidak valid. Masukkan angka.\n";

        clearInput();
    }
}

// ======================================================
// INPUT STRING
// ======================================================

string inputString(const string& message) {

    string value;

    while (true) {

        cout << message;

        getline(cin, value);

        if (!value.empty()) {
            return value;
        }

        cout << "Input tidak boleh kosong.\n";
    }
}

// ======================================================
// TAMPILKAN HEADER
// ======================================================

void displayHeader() {

    cout << "\n";
    cout << "==============================================================\n";
    cout << "           SISTEM PERINGKAT PESERTA KOMPETISI\n";
    cout << "                 STRUKTUR DATA - C++ CLI\n";
    cout << "==============================================================\n";
}

// ======================================================
// MENU UTAMA
// ======================================================

void displayMenu() {

    cout << "\n";
    cout << "---------------------- MENU UTAMA ----------------------\n";
    cout << "1. Tambah Peserta\n";
    cout << "2. Tampilkan Semua Peserta\n";
    cout << "3. Cari Peserta\n";
    cout << "4. Ubah Skor Peserta\n";
    cout << "5. Hapus Peserta\n";
    cout << "6. Tampilkan Ranking - Max Heap\n";
    cout << "7. Tampilkan Ranking - Heap Sort\n";
    cout << "0. Keluar\n";
    cout << "--------------------------------------------------------\n";
}

// ======================================================
// TAMBAH PESERTA
// ======================================================

void addParticipantMenu(
    ParticipantManager& manager
) {

    cout << "\n";
    cout << "=============== TAMBAH PESERTA ===============\n";

    int id = inputInteger(
        "ID Peserta       : "
    );

    string name = inputString(
        "Nama Peserta     : "
    );

    string institution = inputString(
        "Instansi         : "
    );

    double score = inputDouble(
        "Skor (0-100)     : "
    );

    if (score < 0 || score > 100) {

        cout << "\nSkor harus berada pada rentang 0 sampai 100.\n";

        return;
    }

    if (
        manager.addParticipant(
            id,
            name,
            institution,
            score
        )
    ) {

        cout << "\nPeserta berhasil ditambahkan.\n";
    }
    else {

        cout << "\nGagal menambahkan peserta.\n";
        cout << "Periksa ID, kapasitas array, atau data yang dimasukkan.\n";
    }
}

// ======================================================
// UPDATE SCORE
// ======================================================

void updateScoreMenu(
    ParticipantManager& manager
) {

    cout << "\n";
    cout << "=============== UBAH SKOR ===============\n";

    int id = inputInteger(
        "ID Peserta       : "
    );

    double newScore = inputDouble(
        "Skor Baru (0-100): "
    );

    if (newScore < 0 || newScore > 100) {

        cout << "\nSkor harus berada pada rentang 0 sampai 100.\n";

        return;
    }

    if (
        manager.updateScore(
            id,
            newScore
        )
    ) {

        cout << "\nSkor peserta berhasil diperbarui.\n";
        cout << "Max-Heap telah dibangun ulang.\n";
    }
    else {

        cout << "\nGagal mengubah skor.\n";
        cout << "ID peserta mungkin tidak ditemukan.\n";
    }
}

// ======================================================
// DELETE PARTICIPANT
// ======================================================

void deleteParticipantMenu(
    ParticipantManager& manager
) {

    cout << "\n";
    cout << "=============== HAPUS PESERTA ===============\n";

    int id = inputInteger(
        "ID Peserta yang dihapus: "
    );

    if (
        manager.deleteParticipant(id)
    ) {

        cout << "\nPeserta berhasil dihapus.\n";
    }
    else {

        cout << "\nPeserta dengan ID tersebut tidak ditemukan.\n";
    }
}

// ======================================================
// MAIN
// ======================================================

int main() {

    ParticipantManager manager;

    // Memuat 8 data contoh
    manager.loadSampleData();

    int choice;

    do {

        displayHeader();

        cout << "Jumlah peserta saat ini: "
             << manager.getCount()
             << "\n";

        displayMenu();

        choice = inputInteger(
            "Pilih menu: "
        );

        switch (choice) {

            case 1:

                addParticipantMenu(manager);

                break;

            case 2:

                manager.displayParticipants();

                break;

            case 3:

                manager.searchParticipant();

                break;

            case 4:

                updateScoreMenu(manager);

                break;

            case 5:

                deleteParticipantMenu(manager);

                break;

            case 6:

                manager.displayRanking();

                break;

            case 7:

                manager.displaySortedData();

                break;

            case 0:

                cout << "\n";
                cout << "Program selesai.\n";
                cout << "Terima kasih.\n";

                break;

            default:

                cout << "\nPilihan menu tidak tersedia.\n";
                cout << "Silakan pilih menu 0 sampai 7.\n";
        }

        if (choice != 0) {

            cout << "\nTekan ENTER untuk kembali ke menu...";

            cin.get();
        }

    } while (choice != 0);

    return 0;
}