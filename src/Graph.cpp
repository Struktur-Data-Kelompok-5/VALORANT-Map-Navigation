// Graph.cpp
// Implementasi Graph (adjacency list) untuk menyimpan lokasi dan jalur pada map.
// Lokasi = vertex (linked list), jalur = edge (linked list pada tiap vertex).

#include "Graph.h"
#include <iostream>

using namespace std;

// Edge: satu jalur pada adjacency list, hanya menyimpan ID lokasi tujuan.
Edge::Edge(int id) : destinationId(id), next(nullptr) {}

// Vertex: satu lokasi pada map. firstEdge menunjuk daftar jalur milik lokasi ini.
Vertex::Vertex(int newId, const string& newName)
    : id(newId), name(newName), firstEdge(nullptr), next(nullptr) {}

// Graph kosong saat pertama dibuat (belum ada lokasi dan belum ada jalur DFS).
Graph::Graph() : firstVertex(nullptr), lastPathCount(0) {}

// Membebaskan seluruh vertex beserta edge-nya agar tidak terjadi memory leak.
Graph::~Graph() {
    Vertex* current = firstVertex;
    while (current != nullptr) {
        Vertex* temporary = current;
        current = current->next;
        deleteAllEdges(temporary);
        delete temporary;
    }
}

// Mencari lokasi berdasarkan ID dengan menelusuri daftar vertex. Mengembalikan nullptr jika tidak ada.
Vertex* Graph::findVertex(int id) const {
    Vertex* current = firstVertex;
    while (current != nullptr) {
        if (current->id == id) return current;
        current = current->next;
    }
    return nullptr;
}

// Memeriksa apakah sudah ada jalur dari source ke destinationId (dipakai agar jalur tidak ganda).
bool Graph::edgeExists(Vertex* source, int destinationId) const {
    if (source == nullptr) return false;
    Edge* current = source->firstEdge;
    while (current != nullptr) {
        if (current->destinationId == destinationId) return true;
        current = current->next;
    }
    return false;
}

// Menambah lokasi baru di akhir daftar vertex.
// Ditolak jika ID kurang dari 1, nama kosong, atau ID sudah dipakai.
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
    if (firstVertex == nullptr) firstVertex = newVertex;
    else {
        Vertex* current = firstVertex;
        while (current->next != nullptr) current = current->next;
        current->next = newVertex;
    }
    cout << "Lokasi berhasil ditambahkan.\n";
}

// Menampilkan seluruh lokasi (Map Information).
void Graph::displayLocations() const {
    if (firstVertex == nullptr) {
        cout << "Belum ada lokasi.\n";
        return;
    }
    cout << "\n========== MAP INFORMATION ==========\n";
    Vertex* current = firstVertex;
    while (current != nullptr) {
        cout << "ID " << current->id << " - " << current->name << '\n';
        current = current->next;
    }
}

// Mencari lokasi berdasarkan ID lalu menampilkan hasilnya.
void Graph::searchLocation(int id) const {
    Vertex* found = findVertex(id);
    if (found == nullptr) cout << "Lokasi tidak ditemukan.\n";
    else cout << "Lokasi ditemukan: [" << found->id << "] " << found->name << '\n';
}

// Menghapus seluruh edge milik satu vertex.
void Graph::deleteAllEdges(Vertex* vertex) {
    Edge* current = vertex->firstEdge;
    while (current != nullptr) {
        Edge* temporary = current;
        current = current->next;
        delete temporary;
    }
    vertex->firstEdge = nullptr;
}

// Menghapus semua edge yang menuju lokasi dengan ID tertentu pada seluruh vertex.
// Dipakai saat lokasi dihapus supaya tidak ada jalur yang menunjuk ke lokasi yang sudah hilang.
void Graph::removeEdgesTo(int id) {
    for (Vertex* vertex = firstVertex; vertex != nullptr; vertex = vertex->next) {
        Edge* current = vertex->firstEdge;
        Edge* previous = nullptr;
        while (current != nullptr) {
            if (current->destinationId == id) {
                Edge* deleted = current;
                current = current->next;
                if (previous == nullptr) vertex->firstEdge = current;
                else previous->next = current;
                delete deleted;
            } else {
                previous = current;
                current = current->next;
            }
        }
    }
}

// Menghapus lokasi: lepas vertex dari daftar, hapus edge miliknya, lalu hapus edge dari vertex lain yang menuju ke lokasi ini.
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

    if (previous == nullptr) firstVertex = current->next;
    else previous->next = current->next;

    deleteAllEdges(current);
    delete current;
    removeEdgesTo(id);
    cout << "Lokasi dan jalur terkait berhasil dihapus.\n";
}

// Menambah jalur dua arah. Dibuat dua edge, satu di lokasi asal dan satu di lokasi tujuan.
// Edge baru disisipkan di depan adjacency list. Ditolak jika lokasi tidak ada, lokasinya sama, atau jalur sudah ada.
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

// Menghapus satu edge menuju destinationId dari adjacency list sebuah vertex. Mengembalikan true jika edge ditemukan.
bool Graph::removeOneEdge(Vertex* source, int destinationId) {
    Edge* current = source->firstEdge;
    Edge* previous = nullptr;

    while (current != nullptr) {
        if (current->destinationId == destinationId) {
            if (previous == nullptr) source->firstEdge = current->next;
            else previous->next = current->next;
            delete current;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

// Menghapus jalur dua arah (edge di kedua lokasi).
void Graph::deletePath(int sourceId, int destinationId) {
    Vertex* source = findVertex(sourceId);
    Vertex* destination = findVertex(destinationId);

    if (source == nullptr || destination == nullptr) {
        cout << "Lokasi tidak ditemukan.\n";
        return;
    }

    bool removed = removeOneEdge(source, destinationId);
    removeOneEdge(destination, sourceId);

    if (removed) cout << "Jalur berhasil dihapus.\n";
    else cout << "Jalur tidak ditemukan.\n";
}

// Menampilkan adjacency list: setiap lokasi beserta lokasi yang terhubung dengannya (Path Information).
void Graph::displayPaths() const {
    if (firstVertex == nullptr) {
        cout << "Belum ada data jalur.\n";
        return;
    }

    cout << "\n========== PATH INFORMATION ==========\n";
    for (Vertex* current = firstVertex; current != nullptr; current = current->next) {
        cout << current->name << " -> ";
        Edge* edge = current->firstEdge;
        if (edge == nullptr) cout << "(belum memiliki jalur)";

        while (edge != nullptr) {
            Vertex* destination = findVertex(edge->destinationId);
            if (destination != nullptr) {
                cout << destination->name;
                if (edge->next != nullptr) cout << ", ";
            }
            edge = edge->next;
        }
        cout << '\n';
    }
}

// Mencari ID terbesar. Dipakai sebagai ukuran array visited dan parent pada DFS karena ID dipakai sebagai indeks.
int Graph::getMaximumId() const {
    int maximum = 0;
    for (Vertex* current = firstVertex; current != nullptr; current = current->next)
        if (current->id > maximum) maximum = current->id;
    return maximum;
}

// DFS rekursif. Menandai lokasi sebagai dikunjungi, berhenti jika sampai di tujuan,
// lalu mencoba setiap tetangga yang belum dikunjungi. parent[] mencatat lokasi asal tiap lokasi
// supaya jalur bisa disusun kembali. Hasilnya salah satu jalur, belum tentu yang terpendek.
bool Graph::dfs(Vertex* current, int destinationId,
                bool visited[], int parent[], int maxId) const {
    if (current == nullptr) return false;

    visited[current->id] = true;
    if (current->id == destinationId) return true;

    for (Edge* edge = current->firstEdge; edge != nullptr; edge = edge->next) {
        int nextId = edge->destinationId;
        if (nextId >= 0 && nextId <= maxId && !visited[nextId]) {
            parent[nextId] = current->id;
            if (dfs(findVertex(nextId), destinationId, visited, parent, maxId))
                return true;
        }
    }
    return false;
}

// Proses utama Navigation: menjalankan DFS dari lokasi awal ke tujuan.
// Jika jalur ditemukan, jalur disusun dari tujuan ke awal memakai parent[], ditampilkan dari awal ke tujuan,
// lalu dicatat ke riwayat perjalanan.
void Graph::navigate(int startId, int destinationId) {
    lastPathCount = 0;
    Vertex* start = findVertex(startId);
    Vertex* destination = findVertex(destinationId);

    if (start == nullptr || destination == nullptr) {
        cout << "Lokasi awal atau tujuan tidak ditemukan.\n";
        return;
    }
    if (startId == destinationId) {
        cout << "Lokasi awal dan tujuan sama: " << start->name << '\n';
        history.add(start->name);
        lastPath[0] = startId;
        lastPathCount = 1;
        return;
    }

    int maxId = getMaximumId();
    bool* visited = new bool[maxId + 1]();
    int* parent = new int[maxId + 1];
    for (int i = 0; i <= maxId; ++i) parent[i] = -1;

    bool found = dfs(start, destinationId, visited, parent, maxId);
    if (!found) {
        cout << "Jalur dari " << start->name << " menuju "
             << destination->name << " tidak ditemukan.\n";
        delete[] visited;
        delete[] parent;
        return;
    }

    int reversePath[1000];
    int count = 0;
    int currentId = destinationId;
    while (currentId != -1 && count < 1000) {
        reversePath[count++] = currentId;
        if (currentId == startId) break;
        currentId = parent[currentId];
    }

    cout << "\n========== NAVIGATION RESULT ==========\n";
    string route;
    for (int i = count - 1; i >= 0; --i) {
        Vertex* location = findVertex(reversePath[i]);
        if (location != nullptr) {
            cout << location->name;
            route += location->name;
            lastPath[lastPathCount++] = reversePath[i];
            if (i > 0) {
                cout << " -> ";
                route += " -> ";
            }
        }
    }
    cout << "\nJalur ditemukan menggunakan DFS.\n";
    history.add(route);

    delete[] visited;
    delete[] parent;
}

// Fungsi penerus ke TravelHistory (riwayat dikelola oleh singly linked list).
void Graph::displayHistory() const {
    history.display();
}

void Graph::deleteHistory(int position) {
    history.deleteAt(position);
}

void Graph::resetHistory() {
    history.clear();
    cout << "Seluruh riwayat perjalanan berhasil dihapus.\n";
}

// ===== Fungsi bantu untuk GUI =====
// Fungsi bantu GUI: membaca isi struktur data tanpa mencetak apa pun.
int Graph::locationCount() const {
    int total = 0;
    for (Vertex* current = firstVertex; current != nullptr; current = current->next)
        ++total;
    return total;
}

bool Graph::locationAt(int index, int& id, string& name) const {
    if (index < 0) return false;
    Vertex* current = firstVertex;
    int i = 0;
    while (current != nullptr && i < index) {
        current = current->next;
        ++i;
    }
    if (current == nullptr) return false;
    id = current->id;
    name = current->name;
    return true;
}

bool Graph::edgeAt(int vertexIndex, int edgeIndex, int& destinationId) const {
    if (vertexIndex < 0 || edgeIndex < 0) return false;
    Vertex* vertex = firstVertex;
    int i = 0;
    while (vertex != nullptr && i < vertexIndex) {
        vertex = vertex->next;
        ++i;
    }
    if (vertex == nullptr) return false;

    Edge* edge = vertex->firstEdge;
    int j = 0;
    while (edge != nullptr && j < edgeIndex) {
        edge = edge->next;
        ++j;
    }
    if (edge == nullptr) return false;
    destinationId = edge->destinationId;
    return true;
}

// Fungsi bantu GUI: mengambil jalur DFS terakhir agar bisa disorot pada peta.
int Graph::getLastPath(int output[], int maxSize) const {
    int total = (lastPathCount < maxSize) ? lastPathCount : maxSize;
    for (int i = 0; i < total; ++i) output[i] = lastPath[i];
    return total;
}

int Graph::historyCount() const {
    return history.count();
}

bool Graph::historyAt(int position, string& route) const {
    return history.getAt(position, route);
}
