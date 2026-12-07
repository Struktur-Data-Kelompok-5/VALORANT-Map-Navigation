#ifndef TRAVEL_HISTORY_H
#define TRAVEL_HISTORY_H

#include <string>

struct HistoryNode {
    std::string route;
    HistoryNode* next;

    explicit HistoryNode(const std::string& value);
};

class TravelHistory {
private:
    HistoryNode* head;
    HistoryNode* tail;

public:
    TravelHistory();
    ~TravelHistory();

    bool isEmpty() const;
    void add(const std::string& route);
    void display() const;
    void deleteAt(int position);
    void clear();

    // Dipakai GUI (tidak mencetak ke console)
    int count() const;
    bool getAt(int position, std::string& route) const; // posisi mulai dari 1
};

#endif
