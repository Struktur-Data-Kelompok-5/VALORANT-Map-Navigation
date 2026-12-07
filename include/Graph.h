#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include "TravelHistory.h"

struct Edge {
    int destinationId;
    Edge* next;

    explicit Edge(int id);
};

struct Vertex {
    int id;
    std::string name;
    Edge* firstEdge;
    Vertex* next;

    Vertex(int newId, const std::string& newName);
};

class Graph {
private:
    Vertex* firstVertex;
    TravelHistory history;
    int lastPathCount;      // jalur DFS terakhir (untuk GUI)
    int lastPath[1000];

    Vertex* findVertex(int id) const;
    bool edgeExists(Vertex* source, int destinationId) const;
    bool removeOneEdge(Vertex* source, int destinationId);
    void removeEdgesTo(int id);
    void deleteAllEdges(Vertex* vertex);
    int getMaximumId() const;
    bool dfs(Vertex* current, int destinationId,
             bool visited[], int parent[], int maxId) const;

public:
    Graph();
    ~Graph();

    void addLocation(int id, const std::string& name);
    void displayLocations() const;
    void searchLocation(int id) const;
    void deleteLocation(int id);

    void addPath(int sourceId, int destinationId);
    void deletePath(int sourceId, int destinationId);
    void displayPaths() const;

    void navigate(int startId, int destinationId);
    void displayHistory() const;
    void deleteHistory(int position);
    void resetHistory();

    // ---- Fungsi bantu GUI (tidak mencetak ke console) ----
    int locationCount() const;
    bool locationAt(int index, int& id, std::string& name) const;
    bool edgeAt(int vertexIndex, int edgeIndex, int& destinationId) const;
    int getLastPath(int output[], int maxSize) const;
    int historyCount() const;
    bool historyAt(int position, std::string& route) const; // posisi mulai dari 1
};

#endif
