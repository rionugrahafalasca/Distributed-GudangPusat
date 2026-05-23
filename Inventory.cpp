#include "Barang.h"

// Struktur "Gerbong" atau Node
struct Node {
    Barang* data;   // Menyimpan objek barang
    Node* next;     // Alamat gerbong selanjutnya
    
    Node(Barang* b) : data(b), next(nullptr) {}
};

class Inventory {
private:
    Node* head; // Gerbong paling depan

    // ==========================================
    // FUNGSI INTERNAL (Hanya dipakai di dalam class)
    // ==========================================
    
    // Fungsi pembantu untuk mendapatkan node terakhir
    Node* getTail(Node* cur) {
        while (cur != nullptr && cur->next != nullptr)
            cur = cur->next;
        return cur;
    }

    Node* partition(Node* head, Node* end, Node** newHead, Node** newEnd) {
        Node* pivot = end;
        Node *prev = nullptr, *cur = head, *tail = pivot;

        while (cur != pivot) {
            if (cur->data->getId() < pivot->data->getId()) { // Urutkan berdasarkan ID
                if ((*newHead) == nullptr) (*newHead) = cur;
                prev = cur;
                cur = cur->next;
            } else {
                if (prev) prev->next = cur->next;
                Node* tmp = cur->next;
                cur->next = nullptr;
                tail->next = cur;
                tail = cur;
                cur = tmp;
            }
        }

        if ((*newHead) == nullptr) (*newHead) = pivot;
        (*newEnd) = tail;
        return pivot;
    }

    // Fungsi Rekursif Quick Sort
    Node* quickSortRecur(Node* head, Node* end) {
        if (!head || head == end) return head;

        Node *newHead = nullptr, *newEnd = nullptr;
        Node* pivot = partition(head, end, &newHead, &newEnd);

        if (newHead != pivot) {
            Node* tmp = newHead;
            while (tmp->next != pivot) tmp = tmp->next;
            tmp->next = nullptr;

            newHead = quickSortRecur(newHead, tmp);
            tmp = getTail(newHead);
            tmp->next = pivot;
        }

        pivot->next = quickSortRecur(pivot->next, newEnd);
        return newHead;
    }

public:
    // ==========================================
    // FUNGSI PUBLIK (Bisa dipanggil oleh Server.cpp)
    // ==========================================
    
    Inventory() : head(nullptr) {}

    void urutkan() {
        head = quickSortRecur(head, getTail(head));
        std::cout << "Data berhasil diurutkan dengan Quick Sort manual!\n";
    }

    void tambahBarang(Barang* baru) {
        Node* nodeBaru = new Node(baru);
        if (head == nullptr) {
            head = nodeBaru;
        } else {
            Node* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = nodeBaru;
        }
        std::cout << "Barang berhasil ditambahkan ke Linked List!\n";
    }

    void tampilkanSemua() {
        Node* temp = head;
        if (temp == nullptr) {
            std::cout << "Inventaris kosong.\n";
            return;
        }
        while (temp != nullptr) {
            temp->data->displayInfo();
            temp = temp->next;
        }
    }
    
    // Fungsi untuk mencari barang berdasarkan ID menggunakan Binary Search
    Barang* cariBarang(int targetId) {
        // 1. Hitung jumlah total node di Linked List
        int n = 0;
        Node* temp = head;
        while (temp != nullptr) {
            n++;
            temp = temp->next;
        }

        if (n == 0) return nullptr;

        // 2. Buat array pointer sementara untuk menampung alamat objek Barang
        Barang** arrayBarang = new Barang*[n];
        temp = head;
        for (int i = 0; i < n; i++) {
            arrayBarang[i] = temp->data;
            temp = temp->next;
        }

        // Sebelum Binary Search, pastikan data terurut! 
        urutkan(); 

        // 3. Proses Binary Search Manual (Tanpa library <algorithm>)
        int low = 0;
        int high = n - 1;
        Barang* hasil = nullptr;

        while (low <= high) {
            int mid = low + (high - low) / 2;
            
            if (arrayBarang[mid]->getId() == targetId) {
                hasil = arrayBarang[mid]; // Ketemu!
                break;
            }
            else if (arrayBarang[mid]->getId() < targetId) {
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
        }

        delete[] arrayBarang; 
        
        return hasil; 
    }
};