# Sistem Manajemen Inventaris Gudang Pusat Berbasis Client-Server

Proyek ini merupakan implementasi sistem arsitektur *Client-Server* terdistribusi untuk manajemen inventaris barang. Proyek ini dibangun menggunakan bahasa **C++** dengan memanfaatkan **Berkeley Sockets (TCP)** untuk komunikasi jaringan, paradigma **Object-Oriented Programming (OOP)**, serta visualisasi data terstruktur via **JSON interchange**. 

Untuk mengoptimalkan efisiensi pemrosesan data tingkat rendah (*low-level memory management*), seluruh struktur data utama dan algoritma pencarian serta pengurutan dibangun secara manual tanpa bantuan *library* kontainer standar (seperti `std::vector` atau `std::sort`).

---

## Kelompok: Mama Rajen Lapar
* Aryaputra Wiratmaja (2506536540)
* Muhammad Farrel Bayu Prihatmojo (2506646582)
* Rajendra Naufal Wicaksono (2506647244)
* Rio Nugraha (2506647414)

---

## Fitur Utama Sistem

1. **Arsitektur Client-Server (Persistent TCP Connection)**
   * Koneksi berbasis protokol **TCP (`SOCK_STREAM`)** yang menjamin reliabilitas dan urutan pengiriman data inventaris terbebas dari *packet loss*.
   * Menggunakan koneksi *persistent* (awet), di mana *socket* dijaga tetap terbuka sepanjang sesi aplikasi aktif untuk efisiensi jabat tangan (*handshake*) jaringan.
2. **Multithreading Parallelism**
   * Server memanfaatkan `#include <thread>` untuk menangani setiap koneksi kasir/klien baru di jalur (*thread*) paralel yang terpisah secara asinkronus (*non-blocking* via `taging/detach`).
   * Mengamankan performa server agar tidak membeku (*freezing*) saat melayani banyak klien sekaligus secara simultan.
3. **Struktur Data Dinamis: Linked List Manual**
   * Penyimpanan database utama di memori server diimplementasikan menggunakan struktur data *Singly Linked List* manual berbasis alokasi memori dinamis (*pointer* dan *node representation*).
4. **Algoritma Pengurutan: Quick Sort on Linked List**
   * Implementasi algoritma *Divide and Conquer* **Quick Sort** secara manual untuk mengatur ulang posisi *pointer next* pada *node-node* Linked List berdasarkan ID barang (Urutan *Ascending*).
5. **Algoritma Pencarian: Binary Search via Array Pointer ($O(\log n)$)**
   * Pencarian barang super cepat dengan memetakan alamat memori Linked List ke dalam array pointer dinamis lokal sementara, kemudian mengeksekusi algoritma **Binary Search** manual.
6. **Data Interchange Standard: JSON Formatting**
   * Seluruh lalu lintas komunikasi data antara Kasir (`Client.cpp`) dan Gudang Pusat (`Server.cpp`) dibungkus rapi menggunakan format JSON standar industri lewat bantuan pustaka `nlohmann/json.hpp`.

---

## Struktur Direktori Proyek

```text
Distributed-GudangPusat/
├── Barang.h          # Deklarasi Kelas Objek Barang (OOP: Enkapsulasi, Polimorfisme)
├── Inventory.cpp     # Logika Linked List Manual, Quick Sort, & Binary Search
├── Server.cpp        # Otak Sistem (Server Gudang Pusat, Multi-user TCP Threading)
├── Client.cpp        # Antarmuka Pengguna (Terminal Komputer Kasir)
├── README.md         # Dokumentasi Proyek
└── nlohmann/         # Third-Party Library untuk Parsing Format JSON
    └── json.hpp
```

## Panduan Kompilasi dan Eksekusi (WSL / Ubuntu Linux)
Pastikan kamu berada di dalam direktori folder proyek sebelum menjalankan perintah di bawah ini pada terminal Ubuntu/WSL:
1. Kompilasi ProgramLakukan kompilasi file server terlebih dahulu dengan menyertakan library thread (-lpthread), kemudian lakukan kompilasi pada file client.
```Bash# 
Kompilasi Server Gudang Pusat
g++ Server.cpp -o server -lpthread

Kompilasi Client Kasi
g++ Client.cpp -o client
```
2. Menjalankan AplikasiSistem ini membutuhkan minimal 2 jendela/tab terminal terpisah untuk mensimulasikan jaringan.
- Terminal 1 (Jalankan Server Terlebih Dahulu):
```Bash
./server
```
- Terminal 2 (Jalankan Client Kasir 1):
```Bash
./client
```
Aplikasi kasir akan terbuka dan memunculkan menu interaktif (Tambah, Cari, Urutkan, Keluar).
- Terminal 3 (Opsional - Jalankan Client Kasir 2 untuk Tes Multithreading):
```Bash
./client
```
## Protokol Pesan JSON (Data Interchange)
Berikut adalah contoh bentuk standarisasi teks JSON yang dikirimkan melalui fungsi send() pada jaringan:
1. Request Tambah Barang (Client $\rightarrow$ Server):
```JSON
{"perintah": "tambah", "id": 101, "nama": "Resistor 10k", "stok": 50}
```
2. Respon Cari Barang Ketemu (Server $\rightarrow$ Client):
```JSON
{"status": "Ketemu", "nama": "Resistor 10k", "stok": 50}
```
## Analisis Kompleksitas Algoritma (Big-O)
1. Penambahan Barang (tambahBarang): Kompleksitas $O(n)$ karena penyisipan dilakukan pada ujung belakang (Tail) Linked List dengan melakukan traversal dari Head.
2. Pengurutan Data (urutkan - Quick Sort): Kompleksitas rata-rata (Average Case) adalah $O(n \log n)$ yang didapat dari partisi pembagian urutan pointer secara rekursif.
3. Pencarian Data (cariBarang - Binary Search): Kompleksitas pencarian murni adalah $O(\log n)$, didahului oleh penyalinan alamat pointer linear sebesar $O(n)$. Proses ini jauh lebih efisien dibanding Linear Search berulang untuk database skala besar.