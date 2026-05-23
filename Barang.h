#ifndef BARANG_H
#define BARANG_H

#include <iostream>
#include <string>

// Abstraksi: Base Class
class ItemBase {
public:
    virtual void displayInfo() = 0; // Pure Virtual Function
    virtual ~ItemBase() {}
};

// Enkapsulasi: Class Barang
class Barang : public ItemBase {
private:
    int id;
    std::string nama;
    int stok;

public:
    Barang(int id, std::string nama, int stok) 
        : id(id), nama(nama), stok(stok) {}

    // Getter dan Setter (Pilar Enkapsulasi)
    int getId() { return id; }
    std::string getNama() { return nama; }
    int getStok() { return stok; }
    
    void setStok(int s) { stok = s; }

    // Implementasi Method Overriding (Polimorfisme)
    void displayInfo() override {
        std::cout << "ID: " << id << " | Nama: " << nama << " | Stok: " << stok << std::endl;
    }
};

#endif