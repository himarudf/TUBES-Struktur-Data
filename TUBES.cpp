
#include <iostream>
#include <string>
#include "TUBES.h"
using namespace std;

// HELPER FUNCTION
int inputAngka() {
    string input;

    while (true) {
        getline(cin, input);

        if (cin.fail()) {
            return 0;
        }

        int angka = 0;
        bool valid = input.length() > 0 && input.length() <= 9;
        int i = 0;

        while (i < input.length() && valid) {
            if (input[i] >= '0' && input[i] <= '9') {
                angka = angka * 10 + (input[i] - '0');
            } else {
                valid = false;
            }

            i++;
        }

        if (valid) {
            return angka;
        }

        cout << "Input tidak valid! Masukkan angka: ";
    }
}

string getDeskripsiEvidence(int id) {
    if (id == 1) {
        return "Pecahan kaca ditemukan di ruang tamu.";
    } else if (id == 2) {
        return "Noda darah ditemukan di ruang tamu.";
    } else if (id == 3) {
        return "Pisau ditemukan di dapur.";
    } else if (id == 4) {
        return "Cangkir ditemukan di dapur.";
    } else if (id == 5) {
        return "Kain robek ditemukan di kamar tidur.";
    } else if (id == 6) {
        return "Foto ditemukan di kamar tidur.";
    } else if (id == 7) {
        return "Jejak kaki ditemukan di taman.";
    } else if (id == 8) {
        return "Puntung rokok ditemukan di taman.";
    } else {
        return "Tidak ada deskripsi.";
    }
}

string getHasilPemeriksaanEvidence(int id) {
    if (id == 1) {
        return "Pecahan kaca menunjukkan adanya perkelahian. "
               "Terdapat bercak darah pada pecahan kaca.";
    } else if (id == 2) {
        return "Ditemukan darah korban dan darah individu lain "
               "yang belum teridentifikasi.";
    } else if (id == 3) {
        return "Pisau memiliki bekas darah korban, John Anderson.";
    } else if (id == 4) {
        return "Cangkir mengandung sisa kopi dan "
               "sidik jari Michael Anderson.";
    } else if (id == 5) {
        return "Potongan kain berwarna merah berbahan katun "
               "diduga berasal dari bagian lengan pakaian.";
    } else if (id == 6) {
        return "Foto memperlihatkan korban sedang berselisih "
               "dengan seorang wanita berpakaian merah.";
    } else if (id == 7) {
        return "Jejak sepatu berukuran 38 ditemukan "
               "mengarah ke pintu keluar taman.";
    } else if (id == 8) {
        return "Puntung rokok ditemukan di taman. "
               "Rokok tersebut bermerek Black Oak.";
    } else {
        return "Hasil pemeriksaan tidak tersedia.";
    }
}

void updateStatusKoneksi(ListEvidence &L, Graph G, int id) {
    addressEvidence P = searchEvidence(L, id);
    addressVertex V = searchVertex(G, id);

    if (P != nullptr && V != nullptr) {
        if (V->firstEdge != nullptr) {
            P->statusKoneksi = 1;
        } else {
            P->statusKoneksi = 0;
        }
    }
}


// PRIMITIVE SLL
void createList(ListEvidence &L) {
    L.first = nullptr;
    L.last = nullptr;
}

addressEvidence allocateEvidence(int id, string nama,
                                 int idLocation, string namaLocation) {
    addressEvidence P = new Evidence;

    P->idEvidence = id;
    P->namaEvidence = nama;
    P->idLocation = idLocation;
    P->namaLocation = namaLocation;
    P->deskripsi = getDeskripsiEvidence(id);
    P->hasilPemeriksaan = "Belum diperiksa";
    P->statusPemeriksaan = 0;
    P->statusKoneksi = 0;
    P->next = nullptr;

    return P;
}

void insertLast(ListEvidence &L, addressEvidence P) {
    if (P == nullptr) {
        return;
    }

    P->next = nullptr;

    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        L.last->next = P;
        L.last = P;
    }
}

void deleteEvidence(ListEvidence &L, int id) {
    addressEvidence P = L.first;
    addressEvidence prec = nullptr;

    while (P != nullptr && P->idEvidence != id) {
        prec = P;
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Evidence tidak ditemukan." << endl;
        return;
    }

    if (prec == nullptr) {
        L.first = P->next;
    } else {
        prec->next = P->next;
    }

    if (P == L.last) {
        L.last = prec;
    }

    if (L.first == nullptr) {
        L.last = nullptr;
    }

    delete P;

    cout << "Evidence berhasil dihapus." << endl;
}

addressEvidence searchEvidence(ListEvidence L, int id) {
    addressEvidence P = L.first;

    while (P != nullptr) {
        if (P->idEvidence == id) {
            return P;
        }

        P = P->next;
    }

    return nullptr;
}

void updateEvidence(addressEvidence P, string namaBaru) {
    if (P != nullptr) {
        P->namaEvidence = namaBaru;
    }
}

void printEvidence(ListEvidence L) {
    addressEvidence P = L.first;

    if (P == nullptr) {
        cout << "Evidence Inventory masih kosong." << endl;
        return;
    }

    cout << "\n===== EVIDENCE INVENTORY =====" << endl;

    while (P != nullptr) {
        cout << "ID Evidence       : " << P->idEvidence << endl;
        cout << "Nama Evidence     : " << P->namaEvidence << endl;
        cout << "Lokasi            : " << P->namaLocation << endl;

        cout << "Status Pemeriksaan: ";

        if (P->statusPemeriksaan == 0) {
            cout << "Belum diperiksa" << endl;
        } else {
            cout << "Sudah diperiksa" << endl;
        }

        cout << "Status Koneksi    : ";

        if (P->statusKoneksi == 0) {
            cout << "Belum terhubung" << endl;
        } else {
            cout << "Terhubung" << endl;
        }

        cout << "------------------------------" << endl;

        P = P->next;
    }
}


// PRIMITIVE GRAPH
void createGraph(Graph &G) {
    G.firstVertex = nullptr;
}

addressVertex allocateVertex(int id, JenisObjek jenis, string nama) {
    addressVertex V = new Vertex;

    V->idVertex = id;
    V->jenis = jenis;
    V->namaObjek = nama;
    V->visited = false;
    V->firstEdge = nullptr;
    V->next = nullptr;

    return V;
}

addressEdge allocateEdge(int idTujuan) {
    addressEdge E = new Edge;

    E->idTujuan = idTujuan;
    E->next = nullptr;

    return E;
}

void insertVertex(Graph &G, addressVertex V) {
    if (V == nullptr) {
        return;
    }

    if (searchVertex(G, V->idVertex) != nullptr) {
        cout << "Vertex dengan ID tersebut sudah ada." << endl;
        delete V;
        return;
    }

    V->next = nullptr;

    if (G.firstVertex == nullptr) {
        G.firstVertex = V;
    } else {
        addressVertex P = G.firstVertex;

        while (P->next != nullptr) {
            P = P->next;
        }

        P->next = V;
    }
}

addressVertex searchVertex(Graph G, int id) {
    addressVertex V = G.firstVertex;

    while (V != nullptr) {
        if (V->idVertex == id) {
            return V;
        }

        V = V->next;
    }

    return nullptr;
}

void insertEdge(addressVertex V, int idTujuan) {
    if (V == nullptr) {
        return;
    }

    addressEdge E = V->firstEdge;

    while (E != nullptr) {
        if (E->idTujuan == idTujuan) {
            return;
        }

        E = E->next;
    }

    addressEdge P = allocateEdge(idTujuan);

    if (V->firstEdge == nullptr) {
        V->firstEdge = P;
    } else {
        E = V->firstEdge;

        while (E->next != nullptr) {
            E = E->next;
        }

        E->next = P;
    }
}

void deleteEdge(addressVertex V, int idTujuan) {
    if (V == nullptr) {
        return;
    }

    addressEdge E = V->firstEdge;
    addressEdge prec = nullptr;

    while (E != nullptr && E->idTujuan != idTujuan) {
        prec = E;
        E = E->next;
    }

    if (E == nullptr) {
        return;
    }

    if (prec == nullptr) {
        V->firstEdge = E->next;
    } else {
        prec->next = E->next;
    }

    delete E;
}

void printGraph(Graph G) {
    addressVertex V = G.firstVertex;

    cout << "\n===== GRAPH INVESTIGATION BOARD =====" << endl;

    while (V != nullptr) {
        cout << V->idVertex << " - " << V->namaObjek << " : ";

        addressEdge E = V->firstEdge;

        if (E == nullptr) {
            cout << "Tidak memiliki koneksi";
        }

        while (E != nullptr) {
            cout << E->idTujuan;

            if (E->next != nullptr) {
                cout << " -> ";
            }

            E = E->next;
        }

        cout << endl;

        V = V->next;
    }
}

void printConnections(Graph G, int idVertex) {
    addressVertex V = searchVertex(G, idVertex);

    if (V == nullptr) {
        cout << "Vertex tidak ditemukan." << endl;
        return;
    }

    cout << "\nKoneksi dari " << V->namaObjek << ":" << endl;

    addressEdge E = V->firstEdge;

    if (E == nullptr) {
        cout << "Belum memiliki koneksi." << endl;
        return;
    }

    while (E != nullptr) {
        addressVertex tujuan = searchVertex(G, E->idTujuan);

        if (tujuan != nullptr) {
            cout << "- " << tujuan->namaObjek
                 << " (ID: " << tujuan->idVertex << ")" << endl;
        }

        E = E->next;
    }
}

void resetVisited(Graph &G) {
    addressVertex V = G.firstVertex;

    while (V != nullptr) {
        V->visited = false;
        V = V->next;
    }
}

void DFS(Graph &G, addressVertex V) {
    if (V == nullptr || V->visited == true) {
        return;
    }

    V->visited = true;

    cout << V->namaObjek << " -> ";

    addressEdge E = V->firstEdge;

    while (E != nullptr) {
        addressVertex tujuan = searchVertex(G, E->idTujuan);

        if (tujuan != nullptr && tujuan->visited == false) {
            DFS(G, tujuan);
        }

        E = E->next;
    }
}


// SUBPROGRAM EVIDENCE INVENTORY
bool isEvidenceCollected(ListEvidence L, int id) {
    return searchEvidence(L, id) != nullptr;
}

void collectEvidence(ListEvidence &L, int id, string nama,
                     int idLocation, string namaLocation) {
    if (isEvidenceCollected(L, id)) {
        cout << "Evidence sudah pernah dikumpulkan." << endl;
        return;
    }

    addressEvidence P = allocateEvidence(
        id, nama, idLocation, namaLocation
    );

    insertLast(L, P);

    cout << "Evidence berhasil dikumpulkan: "
         << nama << endl;
}

void displayEvidence(ListEvidence L) {
    printEvidence(L);
}

void searchEvidenceByName(ListEvidence L, string nama) {
    addressEvidence P = L.first;
    bool ditemukan = false;

    while (P != nullptr) {
        if (P->namaEvidence == nama) {
            cout << "\nEvidence ditemukan!" << endl;
            cout << "ID Evidence : " << P->idEvidence << endl;
            cout << "Nama        : " << P->namaEvidence << endl;
            cout << "Lokasi      : " << P->namaLocation << endl;

            ditemukan = true;
        }

        P = P->next;
    }

    if (!ditemukan) {
        cout << "Evidence dengan nama tersebut tidak ditemukan."
             << endl;
    }
}

void displayEvidenceDetail(ListEvidence L, int id) {
    addressEvidence P = searchEvidence(L, id);

    if (P == nullptr) {
        cout << "Evidence tidak ditemukan di Inventory." << endl;
        return;
    }

    cout << "\n===== EVIDENCE DETAIL =====" << endl;
    cout << "ID Evidence       : " << P->idEvidence << endl;
    cout << "Nama Evidence     : " << P->namaEvidence << endl;
    cout << "Lokasi            : " << P->namaLocation << endl;
    cout << "Deskripsi         : " << P->deskripsi << endl;
    cout << "Hasil Pemeriksaan : " << P->hasilPemeriksaan << endl;

    cout << "Status Pemeriksaan: ";

    if (P->statusPemeriksaan == 0) {
        cout << "Belum diperiksa" << endl;
    } else {
        cout << "Sudah diperiksa" << endl;
    }

    cout << "Status Koneksi    : ";

    if (P->statusKoneksi == 0) {
        cout << "Belum terhubung" << endl;
    } else {
        cout << "Terhubung" << endl;
    }
}

void examineEvidence(ListEvidence &L, int id) {
    addressEvidence P = searchEvidence(L, id);

    if (P == nullptr) {
        cout << "Evidence belum dikumpulkan." << endl;
        return;
    }

    if (P->statusPemeriksaan == 1) {
        cout << "Evidence sudah diperiksa sebelumnya." << endl;
        cout << "Hasil: " << P->hasilPemeriksaan << endl;
        return;
    }

    P->hasilPemeriksaan = getHasilPemeriksaanEvidence(id);
    P->statusPemeriksaan = 1;

    cout << "\nEvidence berhasil diperiksa." << endl;
    cout << "Hasil Pemeriksaan: "
         << P->hasilPemeriksaan << endl;
}


// SUBPROGRAM CRIME SCENE
void displayLocations() {
    cout << "\n===== BLACKWOOD MANSION =====" << endl;
    cout << "201. Living Room" << endl;
    cout << "202. Kitchen" << endl;
    cout << "203. Bedroom" << endl;
    cout << "204. Garden" << endl;
}

void displayAvailableEvidence(int idLocation) {
    cout << "\n===== AVAILABLE EVIDENCE =====" << endl;

    if (idLocation == 201) {
        cout << "1. Broken Glass (ID: 1)" << endl;
        cout << "2. Blood Stain (ID: 2)" << endl;
    } else if (idLocation == 202) {
        cout << "3. Knife (ID: 3)" << endl;
        cout << "4. Cup (ID: 4)" << endl;
    } else if (idLocation == 203) {
        cout << "5. Torn Fabric (ID: 5)" << endl;
        cout << "6. Photograph (ID: 6)" << endl;
    } else if (idLocation == 204) {
        cout << "7. Footprint (ID: 7)" << endl;
        cout << "8. Cigarette (ID: 8)" << endl;
    } else {
        cout << "Lokasi tidak valid." << endl;
    }
}

void visitLocation(ListEvidence &L) {
    int idLocation;
    int pilihanEvidence;

    displayLocations();

    cout << "\nMasukkan ID lokasi yang ingin dikunjungi: ";
    idLocation = inputAngka();

    if (idLocation < 201 || idLocation > 204) {
        cout << "ID lokasi tidak valid." << endl;
        return;
    }

    displayAvailableEvidence(idLocation);

    cout << "\nMasukkan ID evidence yang ingin dikumpulkan: ";
    pilihanEvidence = inputAngka();

    if (idLocation == 201) {
        if (pilihanEvidence == 1) {
            collectEvidence(L, 1, "Broken Glass",
                            201, "Living Room");
        } else if (pilihanEvidence == 2) {
            collectEvidence(L, 2, "Blood Stain",
                            201, "Living Room");
        } else {
            cout << "Pilihan evidence tidak valid." << endl;
        }
    } else if (idLocation == 202) {
        if (pilihanEvidence == 3) {
            collectEvidence(L, 3, "Knife",
                            202, "Kitchen");
        } else if (pilihanEvidence == 4) {
            collectEvidence(L, 4, "Cup",
                            202, "Kitchen");
        } else {
            cout << "Pilihan evidence tidak valid." << endl;
        }
    } else if (idLocation == 203) {
        if (pilihanEvidence == 5) {
            collectEvidence(L, 5, "Torn Fabric",
                            203, "Bedroom");
        } else if (pilihanEvidence == 6) {
            collectEvidence(L, 6, "Photograph",
                            203, "Bedroom");
        } else {
            cout << "Pilihan evidence tidak valid." << endl;
        }
    } else if (idLocation == 204) {
        if (pilihanEvidence == 7) {
            collectEvidence(L, 7, "Footprint",
                            204, "Garden");
        } else if (pilihanEvidence == 8) {
            collectEvidence(L, 8, "Cigarette",
                            204, "Garden");
        } else {
            cout << "Pilihan evidence tidak valid." << endl;
        }
    }
}


// SUBPROGRAM INVESTIGATION BOARD
void addConnection(Graph &G, ListEvidence &L,
                   int idObjek1, int idObjek2) {
    addressVertex V1 = searchVertex(G, idObjek1);
    addressVertex V2 = searchVertex(G, idObjek2);

    if (V1 == nullptr || V2 == nullptr) {
        cout << "Salah satu objek tidak ditemukan di Graph."
             << endl;
        return;
    }

    if (idObjek1 == idObjek2) {
        cout << "Objek tidak dapat dihubungkan dengan dirinya sendiri."
             << endl;
        return;
    }

    // Evidence harus dikumpulkan terlebih dahulu
    if (V1->jenis == EVIDENCE) {
        if (!isEvidenceCollected(L, idObjek1)) {
            cout << "Evidence pertama belum dikumpulkan." << endl;
            return;
        }
    }

    if (V2->jenis == EVIDENCE) {
        if (!isEvidenceCollected(L, idObjek2)) {
            cout << "Evidence kedua belum dikumpulkan." << endl;
            return;
        }
    }

    addressEdge E = V1->firstEdge;

    while (E != nullptr) {
        if (E->idTujuan == idObjek2) {
            cout << "Koneksi sudah ada." << endl;
            return;
        }

        E = E->next;
    }

    insertEdge(V1, idObjek2);
    insertEdge(V2, idObjek1);

    updateStatusKoneksi(L, G, idObjek1);
    updateStatusKoneksi(L, G, idObjek2);

    cout << "Koneksi berhasil ditambahkan." << endl;
}

void removeConnection(Graph &G, ListEvidence &L,
                      int idObjek1, int idObjek2) {
    addressVertex V1 = searchVertex(G, idObjek1);
    addressVertex V2 = searchVertex(G, idObjek2);

    if (V1 == nullptr || V2 == nullptr) {
        cout << "Salah satu objek tidak ditemukan di Graph."
             << endl;
        return;
    }

    addressEdge E = V1->firstEdge;

    while (E != nullptr && E->idTujuan != idObjek2) {
        E = E->next;
    }

    if (E == nullptr) {
        cout << "Koneksi tidak ditemukan." << endl;
        return;
    }

    deleteEdge(V1, idObjek2);
    deleteEdge(V2, idObjek1);

    updateStatusKoneksi(L, G, idObjek1);
    updateStatusKoneksi(L, G, idObjek2);

    cout << "Koneksi berhasil dihapus." << endl;
}

void displayInvestigationBoard(Graph G) {
    printGraph(G);
}

void traceConnection(Graph &G, int idVertex) {
    addressVertex V = searchVertex(G, idVertex);

    if (V == nullptr) {
        cout << "Vertex tidak ditemukan." << endl;
        return;
    }

    resetVisited(G);

    cout << "\n===== DFS TRACE =====" << endl;

    DFS(G, V);

    cout << "Selesai." << endl;
}


// SUBPROGRAM CASE PROGRESS
void displayCaseProgress(ListEvidence L, int totalEvidence) {
    addressEvidence P = L.first;

    int totalCollected = 0;
    int totalExamined = 0;
    int totalConnected = 0;

    while (P != nullptr) {
        totalCollected++;

        if (P->statusPemeriksaan == 1) {
            totalExamined++;
        }

        if (P->statusKoneksi == 1) {
            totalConnected++;
        }

        P = P->next;
    }

    cout << "\n===== CASE PROGRESS =====" << endl;

    cout << "Evidence terkumpul : "
         << totalCollected << " / " << totalEvidence << endl;

    cout << "Evidence diperiksa : "
         << totalExamined << " / " << totalEvidence << endl;

    cout << "Evidence terhubung : "
         << totalConnected << " / " << totalEvidence << endl;

    if (totalEvidence > 0) {
        if (totalCollected == totalEvidence) {
            cout << "Semua evidence berhasil dikumpulkan!"
                 << endl;
        } else {
            cout << "Investigasi masih berlangsung." << endl;
        }
    }
}


// SUBPROGRAM SUSPECT PROFILE
void displaySuspects(Graph G) {
    addressVertex V = G.firstVertex;

    cout << "\n===== SUSPECTS =====" << endl;

    while (V != nullptr) {
        if (V->jenis == SUSPECT) {
            cout << V->idVertex << ". "
                 << V->namaObjek << endl;
        }

        V = V->next;
    }
}

void displaySuspectDetail(Graph G, int id) {
    addressVertex V = searchVertex(G, id);

    if (V == nullptr || V->jenis != SUSPECT) {
        cout << "Suspect tidak ditemukan." << endl;
        return;
    }

    cout << "\n===== SUSPECT DETAIL =====" << endl;
    cout << "ID Suspect    : " << V->idVertex << endl;
    cout << "Nama          : " << V->namaObjek << endl;

    if (id == 101) {
        cout << "Usia          : 34 tahun" << endl;
        cout << "Pekerjaan     : Pengusaha" << endl;
        cout << "Hubungan      : Adik korban" << endl;
        cout << "Pakaian       : Kemeja putih" << endl;
        cout << "Kondisi Baju  : Tidak ada kerusakan" << endl;
        cout << "Kondisi Fisik : Tidak ada luka" << endl;
        cout << "Ukuran Sepatu : 43" << endl;
        cout << "Merokok       : Tidak" << endl;
        cout << "Alibi         : Mengaku sedang minum kopi di Living Room" << endl;
        cout << "Motif         : Perselisihan warisan keluarga" << endl;

    } else if (id == 102) {
        cout << "Usia          : 29 tahun" << endl;
        cout << "Pekerjaan     : Asisten pribadi" << endl;
        cout << "Hubungan      : Asisten korban" << endl;
        cout << "Pakaian       : Blus merah berbahan katun" << endl;
        cout << "Kondisi Baju  : Robek pada bagian lengan" << endl;
        cout << "Kondisi Fisik : Terdapat luka gores pada tangan" << endl;
        cout << "Ukuran Sepatu : 38" << endl;
        cout << "Merokok       : Tidak" << endl;
        cout << "Alibi         : Mengaku berada di Bedroom" << endl;
        cout << "Motif         : Konflik pekerjaan dengan korban" << endl;

    } else if (id == 103) {
        cout << "Usia          : 38 tahun" << endl;
        cout << "Pekerjaan     : Tukang kebun" << endl;
        cout << "Hubungan      : Pekerja Blackwood Mansion" << endl;
        cout << "Pakaian       : Jaket cokelat" << endl;
        cout << "Kondisi Baju  : Kotor oleh tanah" << endl;
        cout << "Kondisi Fisik : Tidak ada luka" << endl;
        cout << "Ukuran Sepatu : 42" << endl;
        cout << "Merokok       : Ya, merek Black Oak" << endl;
        cout << "Alibi         : Mengaku sedang bekerja di Garden" << endl;
        cout << "Motif         : Perselisihan pembayaran gaji" << endl;
    }

    cout << "------------------------------" << endl;
}


// SUBPROGRAM CASE CONCLUSION
void caseConclusion(int idPilihan, int idPelakuBenar) {
    cout << "\n===== CASE CONCLUSION =====" << endl;

    if (idPilihan == idPelakuBenar) {
        cout << "Selamat! Kamu berhasil mengungkap pelaku."
             << endl;

        cout << "Kasus Murder at Blackwood Mansion "
             << "berhasil diselesaikan." << endl;
    } else {
        cout << "Tuduhan kamu belum tepat!" << endl;
        cout << "Coba periksa kembali barang bukti dan profil tersangka."
             << endl;
        cout << "Lanjutkan investigasi dan coba lagi." << endl;
    }
}
