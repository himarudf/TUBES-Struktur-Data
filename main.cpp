
#include <iostream>
#include <string>
#include "TUBES.h"
using namespace std;

int main() {
    ListEvidence L;
    Graph G;

    createList(L);
    createGraph(G);

    // INISIALISASI SUSPECT
    insertVertex(G, allocateVertex(101, SUSPECT, "Michael Anderson"));
    insertVertex(G, allocateVertex(102, SUSPECT, "Sarah Johnson"));
    insertVertex(G, allocateVertex(103, SUSPECT, "David Miller"));

    // INISIALISASI LOCATION
    insertVertex(G, allocateVertex(201, LOCATION, "Living Room"));
    insertVertex(G, allocateVertex(202, LOCATION, "Kitchen"));
    insertVertex(G, allocateVertex(203, LOCATION, "Bedroom"));
    insertVertex(G, allocateVertex(204, LOCATION, "Garden"));

    // INISIALISASI EVIDENCE
    insertVertex(G, allocateVertex(1, EVIDENCE, "Broken Glass"));
    insertVertex(G, allocateVertex(2, EVIDENCE, "Blood Stain"));
    insertVertex(G, allocateVertex(3, EVIDENCE, "Knife"));
    insertVertex(G, allocateVertex(4, EVIDENCE, "Cup"));
    insertVertex(G, allocateVertex(5, EVIDENCE, "Torn Fabric"));
    insertVertex(G, allocateVertex(6, EVIDENCE, "Photograph"));
    insertVertex(G, allocateVertex(7, EVIDENCE, "Footprint"));
    insertVertex(G, allocateVertex(8, EVIDENCE, "Cigarette"));

    int pilihan = -1;
    int idEvidence;
    int idObjek1;
    int idObjek2;
    int idVertex;
    int idSuspect;
    int idPelakuPilihan;

    // Pelaku yang ditentukan dalam skenario kasus
    int idPelakuBenar = 102;

    // PEMBUKAAN CERITA
    cout << "====================================" << endl;
    cout << " CRIMINAL CASE: INVESTIGATION SYSTEM" << endl;
    cout << "====================================" << endl;
    cout << "\nJohn Anderson ditemukan tewas" << endl;
    cout << "di Blackwood Mansion." << endl;
    cout << "Terdapat tiga orang tersangka dalam kasus ini." << endl;
    cout << "\nTugas kamu adalah mengumpulkan barang bukti," << endl;
    cout << "memeriksa evidence, mempelajari profil tersangka," << endl;
    cout << "dan menemukan hubungan antarpetunjuk." << endl;
    cout << "\nTemukan siapa pelaku sebenarnya!" << endl;

    // MENU UTAMA
    while (pilihan != 0) {
        cout << "\n====================================" << endl;
        cout << " MURDER AT BLACKWOOD MANSION" << endl;
        cout << "====================================" << endl;

        cout << "1. Visit Location / Collect Evidence" << endl;
        cout << "2. Display Evidence Inventory" << endl;
        cout << "3. Search Evidence by Name" << endl;
        cout << "4. Display Evidence Detail" << endl;
        cout << "5. Examine Evidence" << endl;
        cout << "6. Add Connection" << endl;
        cout << "7. Remove Connection" << endl;
        cout << "8. Display Investigation Board" << endl;
        cout << "9. Display Connections" << endl;
        cout << "10. Trace Connection (DFS)" << endl;
        cout << "11. Display Case Progress" << endl;
        cout << "12. Suspect Profile" << endl;
        cout << "13. Case Conclusion" << endl;
        cout << "0. Exit" << endl;

        cout << "------------------------------------" << endl;
        cout << "Masukkan pilihan: ";
        pilihan = inputAngka();

        if (pilihan == 1) {
            visitLocation(L);

        } else if (pilihan == 2) {
            displayEvidence(L);

        } else if (pilihan == 3) {
            string namaEvidence;

            cout << "Masukkan nama evidence: ";
            getline(cin, namaEvidence);

            searchEvidenceByName(L, namaEvidence);

        } else if (pilihan == 4) {
            cout << "Masukkan ID evidence: ";
            idEvidence = inputAngka();

            displayEvidenceDetail(L, idEvidence);

        } else if (pilihan == 5) {
            cout << "Masukkan ID evidence yang ingin diperiksa: ";
            idEvidence = inputAngka();

            examineEvidence(L, idEvidence);

        } else if (pilihan == 6) {
            cout << "Masukkan ID objek pertama: ";
            idObjek1 = inputAngka();

            cout << "Masukkan ID objek kedua: ";
            idObjek2 = inputAngka();

            addConnection(G, L, idObjek1, idObjek2);

        } else if (pilihan == 7) {
            cout << "Masukkan ID objek pertama: ";
            idObjek1 = inputAngka();

            cout << "Masukkan ID objek kedua: ";
            idObjek2 = inputAngka();

            removeConnection(G, L, idObjek1, idObjek2);

        } else if (pilihan == 8) {
            displayInvestigationBoard(G);

        } else if (pilihan == 9) {
            cout << "Masukkan ID objek: ";
            idVertex = inputAngka();

            printConnections(G, idVertex);

        } else if (pilihan == 10) {
            cout << "Masukkan ID objek awal DFS: ";
            idVertex = inputAngka();

            traceConnection(G, idVertex);

        } else if (pilihan == 11) {
            displayCaseProgress(L, 8);

        } else if (pilihan == 12) {
            displaySuspects(G);

            cout << "\nMasukkan ID suspect untuk melihat detail: ";
            idSuspect = inputAngka();

            displaySuspectDetail(G, idSuspect);

        } else if (pilihan == 13) {
            displaySuspects(G);

            cout << "Masukkan ID suspect yang kamu tuduh: ";
            idPelakuPilihan = inputAngka();

            if (idPelakuPilihan >= 101 && idPelakuPilihan <= 103) {
                caseConclusion(idPelakuPilihan, idPelakuBenar);
            } else {
                cout << "ID suspect tidak valid." << endl;
            }

        } else if (pilihan == 0) {
            cout << "\nTerima kasih telah bermain!" << endl;

        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    return 0;
}