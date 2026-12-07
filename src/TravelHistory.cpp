#include "TravelHistory.h"
#include <iostream>

using namespace std;

HistoryNode::HistoryNode(const string& value)
    : route(value), next(nullptr) {}

TravelHistory::TravelHistory() : head(nullptr), tail(nullptr) {}

TravelHistory::~TravelHistory() {
    clear();
}

bool TravelHistory::isEmpty() const {
    return head == nullptr;
}

void TravelHistory::add(const string& route) {
    HistoryNode* newNode = new HistoryNode(route);

    if (isEmpty()) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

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

void TravelHistory::clear() {
    while (head != nullptr) {
        HistoryNode* temporary = head;
        head = head->next;
        delete temporary;
    }
    tail = nullptr;
}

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
