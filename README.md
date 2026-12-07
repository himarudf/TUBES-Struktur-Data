# TUBES-Struktur-Data

## Criminal Case: Investigation System

Program ini merupakan tugas besar mata kuliah Struktur Data yang dibuat
menggunakan bahasa C++. Program ini mengadaptasi mekanisme permainan
*Criminal Case* ke dalam simulasi berbasis console.

Pemain berperan sebagai penyelidik dalam kasus **The Murder at Blackwood
Mansion**. Pemain dapat mengunjungi lokasi, mengumpulkan dan memeriksa
barang bukti, menghubungkan objek pada Investigation Board, serta
menentukan tersangka yang dituduh.

## Struktur Data yang Digunakan

-   **Singly Linked List (SLL):** Menyimpan barang bukti yang sudah
    dikumpulkan. Setiap node menyimpan ID, nama, lokasi, deskripsi,
    hasil pemeriksaan, status pemeriksaan, dan status koneksi.
-   **Graph (Adjacency List):** Menyimpan hubungan antara Evidence,
    Suspect, dan Location pada Investigation Board. Koneksi dibuat
    secara dua arah.
-   **Depth First Search (DFS):** Digunakan untuk menelusuri hubungan
    antarobjek pada Graph.

## Fitur Program

### Crime Scene dan Evidence Inventory

1.  **Visit Location / Collect Evidence**\
    Mengunjungi Living Room, Kitchen, Bedroom, atau Garden, kemudian
    mengumpulkan evidence yang tersedia di lokasi tersebut.
2.  **Display Evidence Inventory**\
    Menampilkan evidence yang sudah dikumpulkan beserta statusnya.
3.  **Search Evidence by Name**\
    Mencari evidence di Inventory berdasarkan nama.
4.  **Display Evidence Detail**\
    Menampilkan detail evidence berdasarkan ID, termasuk deskripsi dan
    status.
5.  **Examine Evidence**\
    Memeriksa evidence yang sudah dikumpulkan dan menampilkan hasil
    pemeriksaannya.

### Investigation Board (Graph)

6.  **Add Connection**\
    Menambahkan hubungan antara dua objek pada Graph.
7.  **Remove Connection**\
    Menghapus hubungan antara dua objek.
8.  **Display Investigation Board**\
    Menampilkan seluruh vertex dan adjacency list pada Graph.
9.  **Display Connections**\
    Menampilkan objek yang terhubung langsung dengan vertex berdasarkan
    ID.
10. **Trace Connection (DFS)**\
    Menelusuri Graph menggunakan algoritma Depth First Search mulai dari
    vertex yang dipilih.

### Case Progress dan Conclusion

11. **Display Case Progress**\
    Menampilkan jumlah evidence yang telah dikumpulkan, diperiksa, dan
    terhubung.
12. **Display Suspects**\
    Menampilkan daftar tersangka beserta ID-nya.
13. **Case Conclusion**\
    Memasukkan ID tersangka yang dituduh dan membandingkannya dengan ID
    pelaku yang ditentukan di program.

## Cara Menjalankan Program

Pastikan compiler C++ (g++) sudah terpasang dan dapat digunakan melalui
terminal.

1.  Buka folder proyek melalui Visual Studio Code.

2.  Buka terminal pada folder proyek.

3.  Compile program dengan perintah:

    ``` bash
    g++ main.cpp TUBES.cpp -o program
    ```

4.  Jalankan program.

    **Windows PowerShell / CMD:**

    ``` powershell
    .\program.exe
    ```

    **Linux / macOS:**

    ``` bash
    ./program
    ```

Jika proses compile tidak menampilkan error, program berhasil dibuat dan
siap dijalankan.

## Struktur File

``` text
TUBES-Struktur-Data/
├── main.cpp
├── TUBES.cpp
├── TUBES.h
├── README.md
└── program.exe  (file hasil compile, dapat dibuat ulang)
```

`program.exe` merupakan hasil compile, bukan source code. File tersebut
boleh dihapus dan dapat dibuat kembali dengan menjalankan perintah
compile.

## Teknologi

-   Bahasa pemrograman: C++
-   IDE: Visual Studio Code
-   Compiler: g++

## Pengembang

Dibuat oleh **Kelompok 3** untuk memenuhi tugas besar mata kuliah
Struktur Data.

### Anggota Kelompok

-   Marco Syahin Maulana Mafau (103052500097)
-   Daffa Wishnuhimaru Majid (103052530010)
-   Faqih Ahmad Nabiyl Rifai (103052500034)
