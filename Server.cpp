#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <thread>
#include "nlohmann/json.hpp"
#include "Barang.h"
#include "Inventory.cpp" 

using json = nlohmann::json;

Inventory gudangUtama;

// Counter global untuk menghitung dan memberi nomor pada Client
int clientCounter = 0;

void handleClient(int client_socket, int nomorClient) {
    char buffer[1024] = {0};
    
    while (true) {
        std::memset(buffer, 0, sizeof(buffer));
        int valread = read(client_socket, buffer, 1024);
        
        if (valread <= 0) {
            break; 
        }
        
        try {
            auto data = json::parse(buffer);
            std::string perintah = data["perintah"];
            
            json responJson;

            std::cout << "\n========================================" << std::endl;
            std::cout << "[LOG SERVER] Menerima data dari [Client " << nomorClient << "]" << std::endl;
            std::cout << "Data Mentah JSON: " << buffer << std::endl;
            std::cout << "----------------------------------------" << std::endl;

            if (perintah == "tambah") {
                int id = data["id"];
                std::string nama = data["nama"];
                int stok = data["stok"];

                std::cout << "-> [Client " << nomorClient << "] menginput BARANG BARU:" << std::endl;
                std::cout << "   ID   : " << id << std::endl;
                std::cout << "   Nama : " << nama << std::endl;
                std::cout << "   Stok : " << stok << std::endl;

                Barang* barangBaru = new Barang(id, nama, stok);
                gudangUtama.tambahBarang(barangBaru);

                responJson["status"] = "Sukses";
                responJson["pesan"] = "Barang berhasil disimpan di server gudang.";
            } 
            else if (perintah == "cari") {
                int targetId = data["id"];
                
                std::cout << "-> [Client " << nomorClient << "] melakukan PENCARIAN:" << std::endl;
                std::cout << "   Mencari ID Barang: " << targetId << std::endl;

                Barang* hasilCari = gudangUtama.cariBarang(targetId);

                if (hasilCari != nullptr) {
                    std::cout << "   Hasil: KETEMU (" << hasilCari->getNama() << ")" << std::endl;
                    responJson["status"] = "Ketemu";
                    responJson["nama"] = hasilCari->getNama();
                    responJson["stok"] = hasilCari->getStok();
                } else {
                    std::cout << "   Hasil: TIDAK KETEMU" << std::endl;
                    responJson["status"] = "Gagal";
                    responJson["pesan"] = "Barang dengan ID tersebut tidak ditemukan.";
                }
            }
            else if (perintah == "urutkan") {
                std::cout << "-> [Client " << nomorClient << "] meminta PENGURUTAN DATABASE (Quick Sort)." << std::endl;
                gudangUtama.urutkan(); 
                
                responJson["status"] = "Sukses";
                responJson["pesan"] = "Database inventaris berhasil diurutkan.";
            }
            std::cout << "========================================" << std::endl;

            std::string responStr = responJson.dump();
            send(client_socket, responStr.c_str(), responStr.length(), 0);

        } catch (json::parse_error& e) {
            std::cout << "[SERVER ERROR] Gagal parsing JSON dari [Client " << nomorClient << "]: " << e.what() << std::endl;
            
            json errorRes = {{"status", "Error"}, {"pesan", "Format JSON salah"}};
            std::string errorStr = errorRes.dump();
            send(client_socket, errorStr.c_str(), errorStr.length(), 0);
        }
    }

    std::cout << "\n[KONEKSI] [Client " << nomorClient << "] telah memutuskan koneksi (Keluar). Socket closed.\n";
    close(client_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 10) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    std::cout << "==================================================\n";
    std::cout << "            SERVER GUDANG PUSAT(8080)             \n";
    std::cout << "==================================================\n";

    while (true) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue; 
        }

        clientCounter++;
        int currentClientNum = clientCounter;

        std::cout << "\n[KONEKSI] Client baru terhubung! Teridentifikasi sebagai -> [Client " << currentClientNum << "]\n";
        std::thread t(handleClient, new_socket, currentClientNum);
        t.detach(); 
    }

    close(server_fd);
    return 0;
}