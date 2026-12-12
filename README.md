
# TUBES-Struktur-Data

## Criminal Case: Investigation System

Program ini merupakan tugas besar mata kuliah Struktur Data yang dibuat menggunakan bahasa C++. Program ini mengadaptasi mekanisme permainan Criminal Case ke dalam bentuk simulasi berbasis console.

Pemain berperan sebagai penyelidik dalam kasus **The Murder at Blackwood Mansion**, yaitu kasus pembunuhan terhadap John Anderson.

Pemain dapat mengunjungi lokasi investigasi, mengumpulkan barang bukti, melakukan pemeriksaan lanjutan terhadap barang bukti, mempelajari profil tersangka, serta menghubungkan berbagai objek melalui Investigation Board.

Hasil pemeriksaan barang bukti dapat dibandingkan dengan informasi profil tersangka sebagai dasar untuk melakukan deduksi dan menentukan kesimpulan kasus.

## Struktur Data yang Digunakan

### 1. Singly Linked List (SLL)

Digunakan untuk menyimpan dan mengelola barang bukti yang telah dikumpulkan dalam Evidence Inventory.

Setiap node Evidence menyimpan informasi:

- ID Evidence
- Nama Evidence
- ID Location
- Nama Location
- Deskripsi Evidence
- Hasil Pemeriksaan
- Status Pemeriksaan
- Status Koneksi
- Pointer Next

Barang bukti tidak hanya disimpan, tetapi juga dapat ditelaah lebih lanjut melalui fitur Evidence Detail dan Evidence Examination.

Hasil pemeriksaan dan perubahan status disimpan pada node yang sama tanpa membuat node baru.

### 2. Graph (Adjacency List)

Digunakan untuk merepresentasikan hubungan antarobjek investigasi melalui Investigation Board.

Graph memiliki tiga jenis vertex:

- Evidence (Barang Bukti)
- Suspect (Tersangka)
- Location (Lokasi)

Data vertex disimpan menggunakan linked list, sedangkan setiap vertex memiliki adjacency list untuk menyimpan daftar koneksinya.

Graph bersifat undirected, sehingga setiap koneksi antarobjek disimpan secara dua arah.

Status koneksi Evidence pada SLL diperbarui berdasarkan kondisi koneksinya pada Graph.

### 3. Depth First Search (DFS)

DFS merupakan algoritma yang digunakan untuk menelusuri hubungan antarvertex pada Graph secara mendalam.

DFS memungkinkan pemain mengetahui hubungan langsung maupun tidak langsung antarobjek investigasi.

Atribut visited digunakan untuk mencegah kunjungan berulang terhadap vertex yang sama. Seluruh status visited diatur ulang sebelum penelusuran DFS dilakukan.

## Fitur Program

### Crime Scene dan Evidence Inventory

1. **Visit Location / Collect Evidence**

   Mengunjungi lokasi investigasi dan mengumpulkan barang bukti yang tersedia. Barang bukti yang dikumpulkan akan disimpan pada SLL.
2. **Display Evidence Inventory**

   Menampilkan seluruh barang bukti yang telah dikumpulkan beserta status pemeriksaan dan status koneksinya.
3. **Search Evidence by Name**

   Mencari barang bukti pada Evidence Inventory berdasarkan nama.
4. **Display Evidence Detail**

   Menampilkan informasi detail barang bukti berdasarkan ID, termasuk lokasi penemuan, deskripsi, hasil pemeriksaan, dan status barang bukti.
5. **Examine Evidence**

   Melakukan pemeriksaan lanjutan terhadap barang bukti untuk memperoleh petunjuk tambahan.

   Sebagai contoh, pisau yang ditemukan di dapur dapat diperiksa lebih lanjut untuk mengetahui bahwa terdapat bekas darah korban pada pisau tersebut.

   Hasil pemeriksaan dan status pemeriksaan diperbarui pada node SLL yang sama.

### Investigation Board (Graph)

6. **Add Connection**

   Menambahkan hubungan dua arah antara objek pada Graph berdasarkan hasil investigasi pemain.

   Evidence harus dikumpulkan terlebih dahulu sebelum dapat dihubungkan. Program juga mencegah koneksi duplikat dan koneksi suatu objek dengan dirinya sendiri.
7. **Remove Connection**

   Menghapus hubungan dua arah antara objek pada Graph setelah memastikan koneksi tersebut tersedia.

   Status koneksi barang bukti diperbarui berdasarkan koneksi yang masih dimiliki.
8. **Display Investigation Board**

   Menampilkan seluruh vertex beserta adjacency list pada Graph.
9. **Display Connections**

   Menampilkan objek yang terhubung secara langsung dengan vertex tertentu berdasarkan ID.
10. **Trace Connection (DFS)**

    Melakukan penelusuran Graph menggunakan algoritma Depth First Search untuk mengetahui keterkaitan langsung maupun tidak langsung antarobjek investigasi.

### Case Progress dan Conclusion

11. **Display Case Progress**

    Menampilkan jumlah barang bukti yang telah dikumpulkan, diperiksa, dan terhubung pada Investigation Board.
12. **Suspect Profile**

    Menampilkan daftar tersangka beserta informasi detail mengenai:

    - Usia
    - Pekerjaan
    - Hubungan dengan korban
    - Pakaian
    - Kondisi pakaian
    - Kondisi fisik
    - Ukuran sepatu
    - Kebiasaan merokok
    - Alibi
    - Motif potensial

    Informasi tersebut dapat dibandingkan dengan hasil pemeriksaan barang bukti untuk mendukung proses deduksi pemain.
13. **Case Conclusion**

    Pemain menentukan tersangka yang dituduh sebagai pelaku berdasarkan hasil investigasi.

    Program membandingkan ID tersangka yang dipilih dengan ID pelaku yang telah ditentukan dalam skenario kasus.
14. **Exit**

    Mengakhiri program.

## Alur Permainan

1. Mengunjungi lokasi investigasi.
2. Mengumpulkan barang bukti.
3. Melihat Evidence Inventory.
4. Menelaah detail barang bukti.
5. Melakukan pemeriksaan lanjutan terhadap barang bukti.
6. Mempelajari profil tersangka.
7. Membandingkan hasil pemeriksaan dengan profil tersangka.
8. Membentuk koneksi pada Investigation Board.
9. Menelusuri hubungan antarobjek menggunakan DFS.
10. Menentukan kesimpulan kasus.

Pemain memiliki kebebasan dalam menentukan urutan investigasi dan membentuk koneksi berdasarkan dugaan masing-masing.

Investigation Board digunakan untuk merepresentasikan hasil deduksi pemain, bukan menentukan pelaku secara otomatis.

## Data Investigasi

### Location dan Evidence

| ID Location | Location    | ID Evidence | Evidence     |
| ----------- | ----------- | ----------- | ------------ |
| 201         | Living Room | 1           | Broken Glass |
| 201         | Living Room | 2           | Blood Stain  |
| 202         | Kitchen     | 3           | Knife        |
| 202         | Kitchen     | 4           | Cup          |
| 203         | Bedroom     | 5           | Torn Fabric  |
| 203         | Bedroom     | 6           | Photograph   |
| 204         | Garden      | 7           | Footprint    |
| 204         | Garden      | 8           | Cigarette    |

### Suspect

| ID Suspect | Nama Suspect     |
| ---------- | ---------------- |
| 101        | Michael Anderson |
| 102        | Sarah Johnson    |
| 103        | David Miller     |

## Validasi Program

Program menerapkan beberapa validasi untuk menjaga konsistensi data dan mencegah kesalahan input pengguna.

- Mencegah pengumpulan barang bukti yang sama lebih dari satu kali.
- Mencegah penambahan vertex dengan ID yang sama.
- Mencegah penambahan koneksi duplikat.
- Mencegah koneksi suatu objek dengan dirinya sendiri.
- Memastikan kedua vertex tersedia sebelum membuat koneksi.
- Memastikan barang bukti telah dikumpulkan sebelum dihubungkan.
- Memastikan koneksi tersedia sebelum dihapus.
- Memperbarui status koneksi barang bukti setelah penambahan dan penghapusan edge.
- Melakukan reset visited sebelum setiap penelusuran DFS.
- Memastikan ID tersangka yang dipilih pada Case Conclusion valid.
- Memvalidasi input angka dan menolak input berupa huruf, desimal, maupun karakter yang tidak sesuai.

Seluruh struktur data diimplementasikan secara manual menggunakan struct dan pointer tanpa menggunakan container STL siap pakai.

## Cara Menjalankan Program

Pastikan compiler C++ (g++) sudah terpasang dan dapat digunakan melalui terminal.

1. Buka folder proyek melalui Visual Studio Code.
2. Buka terminal pada folder proyek.
3. Compile program menggunakan perintah berikut:

```bash
g++ main.cpp TUBES.cpp -o program
```

4. Jalankan program.

### Windows (PowerShell / CMD)

```powershell
.\program.exe
```

### Linux / macOS

```bash
./program
```

Jika proses kompilasi tidak menampilkan error, program berhasil dibuat dan siap dijalankan.

## Struktur File

```text
TUBES-Struktur-Data/
├── main.cpp
├── TUBES.cpp
├── TUBES.h
└── README.md
```

| File      | Keterangan                                                                                    |
| --------- | --------------------------------------------------------------------------------------------- |
| main.cpp  | Program utama, inisialisasi data, dan pengelolaan menu.                                       |
| TUBES.h   | Deklarasi struktur data dan fungsi yang digunakan.                                            |
| TUBES.cpp | Implementasi fungsi primitif dan non-primitif, mekanisme investigasi, serta validasi program. |
| README.md | Dokumentasi proyek.                                                                           |

File program.exe merupakan hasil kompilasi, bukan source code. File tersebut dapat dihapus dan dibuat kembali melalui proses kompilasi.

## Teknologi yang Digunakan

- Bahasa Pemrograman: C++
- IDE: Visual Studio Code
- Compiler: g++
- Library: iostream dan string
- Struktur Data: Singly Linked List dan Graph
- Representasi Graph: Adjacency List
- Algoritma Penelusuran: Depth First Search (DFS)
- Antarmuka: Console-Based Application

## Pengembang

Dibuat oleh **Kelompok 3** kelas **DS-49-01** untuk memenuhi tugas besar mata kuliah Struktur Data.

### Anggota Kelompok

| Nama                       | NIM          |
| -------------------------- | ------------ |
| Marco Syahin Maulana Mafau | 103052500097 |
| Daffa Wishnuhimaru Majid   | 103052530010 |
| Faqih Ahmad Nabiyl Rifai   | 103052500034 |
