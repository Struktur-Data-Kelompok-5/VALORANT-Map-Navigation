
#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <unordered_map>
#include <unordered_set>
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

    Vertex* findVertex(int id) const;
    bool edgeExists(Vertex* source, int destinationId) const;
    bool removeOneEdge(Vertex* source, int destinationId);
    void removeEdgesTo(int id);
    void deleteAllEdges(Vertex* vertex);

    bool dfs(Vertex* current, int destinationId,
             std::unordered_set<int>& visited,
             std::unordered_map<int, int>& parent) const;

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
};

#endif
