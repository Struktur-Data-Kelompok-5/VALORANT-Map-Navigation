
#include "Graph.h"
#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <functional>

using namespace std;

// Constructor untuk Edge
Edge::Edge(int id) : destinationId(id), next(nullptr) {}

// Constructor untuk Vertex
Vertex::Vertex(int newId, const string& newName)
    : id(newId), name(newName), firstEdge(nullptr), next(nullptr) {}

// Constructor Graph
Graph::Graph() : firstVertex(nullptr) {}

// Destructor Graph
Graph::~Graph() {
    Vertex* current = firstVertex;

    while (current != nullptr) {
        Vertex* temporary = current;
        current = current->next;

        deleteAllEdges(temporary);
        delete temporary;
    }
}

// Mencari lokasi berdasarkan ID
Vertex* Graph::findVertex(int id) const {
    Vertex* current = firstVertex;

    while (current != nullptr) {
        if (current->id == id) {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

// Memeriksa apakah jalur sudah tersedia
bool Graph::edgeExists(Vertex* source, int destinationId) const {
    if (source == nullptr) {
        return false;
    }

    Edge* current = source->firstEdge;

    while (current != nullptr) {
        if (current->destinationId == destinationId) {
            return true;
        }

        current = current->next;
    }

    return false;
}

// Menambahkan lokasi
void Graph::addLocation(int id, const string& name) {
    if (id <= 0 || name.empty()) {
        cout << "ID dan nama lokasi harus valid.\n";
        return;
    }

    if (findVertex(id) != nullptr) {
        cout << "ID lokasi sudah digunakan.\n";
        return;
    }

    Vertex* newVertex = new Vertex(id, name);

    if (firstVertex == nullptr) {
        firstVertex = newVertex;
    } else {
        Vertex* current = firstVertex;

        while (current->next != nullptr) {
            current = current->next;
        }

        current->next = newVertex;
    }

    cout << "Lokasi berhasil ditambahkan.\n";
}

// Menampilkan seluruh lokasi
void Graph::displayLocations() const {
    if (firstVertex == nullptr) {
        cout << "Belum ada lokasi.\n";
        return;
    }

    cout << "\n========== MAP INFORMATION ==========\n";

    Vertex* current = firstVertex;

    while (current != nullptr) {
        cout << "ID " << current->id
             << " - " << current->name << '\n';

        current = current->next;
    }
}

// Mencari dan menampilkan lokasi
void Graph::searchLocation(int id) const {
    Vertex* found = findVertex(id);

    if (found == nullptr) {
        cout << "Lokasi tidak ditemukan.\n";
    } else {
        cout << "Lokasi ditemukan: ["
             << found->id << "] "
             << found->name << '\n';
    }
}

// Menghapus seluruh edge pada vertex
void Graph::deleteAllEdges(Vertex* vertex) {
    if (vertex == nullptr) {
        return;
    }

    Edge* current = vertex->firstEdge;

    while (current != nullptr) {
        Edge* temporary = current;
        current = current->next;

        delete temporary;
    }

    vertex->firstEdge = nullptr;
}

// Menghapus seluruh jalur yang menuju lokasi tertentu
void Graph::removeEdgesTo(int id) {
    Vertex* vertex = firstVertex;

    while (vertex != nullptr) {
        Edge* current = vertex->firstEdge;
        Edge* previous = nullptr;

        while (current != nullptr) {
            if (current->destinationId == id) {
                Edge* deleted = current;
                current = current->next;

                if (previous == nullptr) {
                    vertex->firstEdge = current;
                } else {
                    previous->next = current;
                }

                delete deleted;
            } else {
                previous = current;
                current = current->next;
            }
        }

        vertex = vertex->next;
    }
}

// Menghapus lokasi
void Graph::deleteLocation(int id) {
    Vertex* current = firstVertex;
    Vertex* previous = nullptr;

    while (current != nullptr && current->id != id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Lokasi tidak ditemukan.\n";
        return;
    }

    if (previous == nullptr) {
        firstVertex = current->next;
    } else {
        previous->next = current->next;
    }

    deleteAllEdges(current);
    delete current;

    removeEdgesTo(id);

    cout << "Lokasi dan jalur terkait berhasil dihapus.\n";
}

// Menambahkan jalur dua arah
void Graph::addPath(int sourceId, int destinationId) {
    Vertex* source = findVertex(sourceId);
    Vertex* destination = findVertex(destinationId);

    if (source == nullptr || destination == nullptr) {
        cout << "Lokasi awal atau tujuan tidak ditemukan.\n";
        return;
    }

    if (sourceId == destinationId) {
        cout << "Jalur tidak boleh menghubungkan lokasi yang sama.\n";
        return;
    }

    if (edgeExists(source, destinationId)) {
        cout << "Jalur tersebut sudah tersedia.\n";
        return;
    }

    Edge* edgeA = new Edge(destinationId);
    edgeA->next = source->firstEdge;
    source->firstEdge = edgeA;

    Edge* edgeB = new Edge(sourceId);
    edgeB->next = destination->firstEdge;
    destination->firstEdge = edgeB;

    cout << "Jalur dua arah berhasil ditambahkan.\n";
}

// Menghapus satu edge
bool Graph::removeOneEdge(Vertex* source, int destinationId) {
    if (source == nullptr) {
        return false;
    }

    Edge* current = source->firstEdge;
    Edge* previous = nullptr;

    while (current != nullptr) {
        if (current->destinationId == destinationId) {
            if (previous == nullptr) {
                source->firstEdge = current->next;
            } else {
                previous->next = current->next;
            }

            delete current;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

// Menghapus jalur dua arah
void Graph::deletePath(int sourceId, int destinationId) {
    Vertex* source = findVertex(sourceId);
    Vertex* destination = findVertex(destinationId);

    if (source == nullptr || destination == nullptr) {
        cout << "Lokasi tidak ditemukan.\n";
        return;
    }

    bool removed = removeOneEdge(source, destinationId);

    removeOneEdge(destination, sourceId);

    if (removed) {
        cout << "Jalur berhasil dihapus.\n";
    } else {
        cout << "Jalur tidak ditemukan.\n";
    }
}

// Menampilkan seluruh jalur
void Graph::displayPaths() const {
    if (firstVertex == nullptr) {
        cout << "Belum ada data jalur.\n";
        return;
    }

    cout << "\n========== PATH INFORMATION ==========\n";

    for (Vertex* current = firstVertex;
         current != nullptr;
         current = current->next) {

        cout << current->name << " -> ";

        Edge* edge = current->firstEdge;

        if (edge == nullptr) {
            cout << "(belum memiliki jalur)";
        }

        while (edge != nullptr) {
            Vertex* destination = findVertex(edge->destinationId);

            if (destination != nullptr) {
                cout << destination->name;

                if (edge->next != nullptr) {
                    cout << ", ";
                }
            }

            edge = edge->next;
        }

        cout << '\n';
    }
}

// Navigasi menggunakan Depth-First Search
void Graph::navigate(int startId, int destinationId) {
    Vertex* start = findVertex(startId);
    Vertex* destination = findVertex(destinationId);

    if (start == nullptr || destination == nullptr) {
        cout << "Lokasi awal atau tujuan tidak ditemukan.\n";
        return;
    }

    if (startId == destinationId) {
        cout << "Lokasi awal dan tujuan sama: "
             << start->name << '\n';

        history.add(start->name);
        return;
    }

    unordered_set<int> visited;
    unordered_map<int, int> parent;

    // Fungsi DFS rekursif
    function<bool(Vertex*)> dfs = [&](Vertex* current) {
        if (current == nullptr) {
            return false;
        }

        visited.insert(current->id);

        if (current->id == destinationId) {
            return true;
        }

        Edge* edge = current->firstEdge;

        while (edge != nullptr) {
            int nextId = edge->destinationId;

            if (visited.find(nextId) == visited.end()) {
                parent[nextId] = current->id;

                if (dfs(findVertex(nextId))) {
                    return true;
                }
            }

            edge = edge->next;
        }

        return false;
    };

    bool found = dfs(start);

    if (!found) {
        cout << "Jalur dari " << start->name
             << " menuju " << destination->name
             << " tidak ditemukan.\n";

        return;
    }

    // Menyusun kembali rute dari tujuan ke awal
    vector<int> reversePath;

    int currentId = destinationId;
    reversePath.push_back(currentId);

    while (currentId != startId) {
        auto parentIt = parent.find(currentId);

        if (parentIt == parent.end()) {
            cout << "Rute tidak dapat dibentuk.\n";
            return;
        }

        currentId = parentIt->second;
        reversePath.push_back(currentId);
    }

    // Menampilkan rute dari awal ke tujuan
    cout << "\n========== NAVIGATION RESULT ==========\n";

    string route;

    for (int i = static_cast<int>(reversePath.size()) - 1;
         i >= 0; --i) {

        Vertex* location = findVertex(reversePath[i]);

        if (location != nullptr) {
            cout << location->name;
            route += location->name;

            if (i > 0) {
                cout << " -> ";
                route += " -> ";
            }
        }
    }

    cout << "\nJalur ditemukan menggunakan DFS.\n";

    history.add(route);
}

// Menampilkan riwayat perjalanan
void Graph::displayHistory() const {
    history.display();
}

// Menghapus satu riwayat perjalanan
void Graph::deleteHistory(int position) {
    history.deleteAt(position);
}

// Menghapus seluruh riwayat perjalanan
void Graph::resetHistory() {
    history.clear();

    cout << "Seluruh riwayat perjalanan berhasil dihapus.\n";
}
