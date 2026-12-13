// TravelHistory.cpp
// Implementasi Singly Linked List untuk menyimpan riwayat perjalanan.

#include "TravelHistory.h"
#include <iostream>

using namespace std;

// Satu node riwayat berisi satu rute perjalanan (teks) dan pointer ke node berikutnya.
HistoryNode::HistoryNode(const string& value)
    : route(value), next(nullptr) {}

// Riwayat kosong: head dan tail belum menunjuk node apa pun.
TravelHistory::TravelHistory() : head(nullptr), tail(nullptr) {}

TravelHistory::~TravelHistory() {
    clear();
}

// Riwayat kosong jika head belum menunjuk node.
bool TravelHistory::isEmpty() const {
    return head == nullptr;
}

// Menambah riwayat di akhir list lewat pointer tail (tanpa menelusuri seluruh list).
void TravelHistory::add(const string& route) {
    HistoryNode* newNode = new HistoryNode(route);

    if (isEmpty()) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

// Menelusuri list dari head sehingga riwayat tampil sesuai urutan pencatatan.
void TravelHistory::display() const {
    if (isEmpty()) {
        cout << "Belum ada riwayat perjalanan.\n";
        return;
    }

    cout << "\n========== TRAVEL HISTORY ==========\n";
    HistoryNode* current = head;
    int number = 1;

    while (current != nullptr) {
        cout << number++ << ". " << current->route << '\n';
        current = current->next;
    }
}

// Menghapus riwayat pada nomor urut tertentu (mulai dari 1).
// Pointer node sebelumnya dihubungkan ke node sesudahnya; tail diperbarui jika node terakhir yang dihapus.
void TravelHistory::deleteAt(int position) {
    if (position <= 0 || isEmpty()) {
        cout << "Nomor riwayat tidak valid.\n";
        return;
    }

    HistoryNode* current = head;
    HistoryNode* previous = nullptr;
    int index = 1;

    while (current != nullptr && index < position) {
        previous = current;
        current = current->next;
        ++index;
    }

    if (current == nullptr) {
        cout << "Riwayat tidak ditemukan.\n";
        return;
    }

    if (previous == nullptr) head = current->next;
    else previous->next = current->next;

    if (current == tail) tail = previous;

    delete current;
    cout << "Riwayat berhasil dihapus.\n";
}

// Menghapus seluruh node riwayat.
void TravelHistory::clear() {
    while (head != nullptr) {
        HistoryNode* temporary = head;
        head = head->next;
        delete temporary;
    }
    tail = nullptr;
}

// Fungsi bantu GUI: menghitung jumlah riwayat tanpa mencetak.
int TravelHistory::count() const {
    int total = 0;
    for (HistoryNode* current = head; current != nullptr; current = current->next)
        ++total;
    return total;
}

bool TravelHistory::getAt(int position, string& route) const {
    if (position <= 0) return false;
    HistoryNode* current = head;
    int index = 1;
    while (current != nullptr && index < position) {
        current = current->next;
        ++index;
    }
    if (current == nullptr) return false;
    route = current->route;
    return true;
}
