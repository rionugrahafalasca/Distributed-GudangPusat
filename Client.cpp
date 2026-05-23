#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string>
#include "nlohmann/json.hpp"

using json = nlohmann::json;

void kirimKeServer(int sock, json& dataKeServer) {
    std::string jsonString = dataKeServer.dump();
    send(sock, jsonString.c_str(), jsonString.length(), 0);
    
    char buffer[1024] = {0};
    read(sock, buffer, 1024);
    std::cout << "\n[RESPON SERVER]: " << buffer << "\n";
}

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;

    // KONEKSI DILAKUKAN SEKALI DI AWAL
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        std::cout << "Socket creation error\n";
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        std::cout << "Invalid address\n";
        return -1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cout << "Server sedang offline atau koneksi gagal!\n";
        return -1;
    }

    int pilihan;
    do {
        std::cout << "\n=== MENU CLIENT KASIR ===\n";
        std::cout << "1. Tambah Barang Baru (Linked List)\n";
        std::cout << "2. Cari Barang Berdasarkan ID (Binary Search)\n";
        std::cout << "3. Urutkan Database Barang (Quick Sort)\n";
        std::cout << "4. Keluar Aplikasi\n";
        std::cout << "Pilih menu (1-4): ";
        std::cin >> pilihan;

        json request;

        if (pilihan == 1) {
            int id, stok;
            std::string nama;
            std::cout << "Masukkan ID Barang: "; std::cin >> id;
            std::cout << "Masukkan Nama Barang: "; std::cin.ignore(); std::getline(std::cin, nama);
            std::cout << "Masukkan Jumlah Stok: "; std::cin >> stok;

            request["perintah"] = "tambah";
            request["id"] = id;
            request["nama"] = nama;
            request["stok"] = stok;
            kirimKeServer(sock, request);
        } 
        else if (pilihan == 2) {
            int id;
            std::cout << "Masukkan ID Barang yang dicari: "; std::cin >> id;
            request["perintah"] = "cari";
            request["id"] = id;
            kirimKeServer(sock, request);
        }
        else if (pilihan == 3) {
            request["perintah"] = "urutkan";
            kirimKeServer(sock, request);
        }
    } while (pilihan != 4);

    // Kirim sinyal disconnect ke server jika keluar
    close(sock);
    return 0;
}