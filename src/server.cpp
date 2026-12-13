#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <streambuf>
#include <regex>
#include <functional>
#include <cstring>
#ifdef _WIN32
  #include <winsock2.h>
  #include <ws2tcpip.h>
  using socket_t = SOCKET;
  static void closeSocket(socket_t s) { closesocket(s); }
#else
  #include <sys/types.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <unistd.h>
  using socket_t = int;
  static void closeSocket(socket_t s) { close(s); }
#endif
using namespace std;

#include "Graph.h"

// Data awal: penyederhanaan map Ascent (nama area mengikuti callout map)
void seedMap(Graph& map) {
    map.addLocation(1, "Attacker Spawn");
    map.addLocation(2, "A Main");
    map.addLocation(3, "A Site");
    map.addLocation(4, "A Lobby");
    map.addLocation(5, "Mid Top");
    map.addLocation(6, "Mid Courtyard");
    map.addLocation(7, "Mid Market");
    map.addLocation(8, "B Main");
    map.addLocation(9, "B Site");
    map.addLocation(10, "Defender Spawn");

    map.addPath(1, 2);
    map.addPath(2, 3);
    map.addPath(3, 4);
    map.addPath(1, 5);
    map.addPath(5, 6);
    map.addPath(4, 6);
    map.addPath(6, 7);
    map.addPath(7, 9);
    map.addPath(1, 8);
    map.addPath(8, 9);
    map.addPath(7, 10);
    map.addPath(3, 10);
}

// Mengubah teks agar aman dimasukkan ke JSON (tanda kutip, garis miring, baris baru).
string jsonEscape(const string& value) {
    string out;
    for (unsigned char c : value) {
        switch (c) {
            case '\\': out += "\\\\"; break;
            case '"': out += "\\\""; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default: if (c >= 32) out += static_cast<char>(c);
        }
    }
    return out;
}

// Mengambil nilai teks dari body JSON permintaan berdasarkan nama kunci.
string getString(const string& body, const string& key) {
    regex pattern("\\\"" + key + "\\\"\\s*:\\s*\\\"((?:\\\\.|[^\\\"\\\\])*)\\\"");
    smatch match;
    if (!regex_search(body, match, pattern)) return "";
    string value = match[1].str();
    string decoded;
    for (size_t i = 0; i < value.size(); ++i) {
        if (value[i] == '\\' && i + 1 < value.size()) {
            char n = value[++i];
            if (n == 'n') decoded += '\n'; else if (n == 'r') decoded += '\r';
            else if (n == 't') decoded += '\t'; else decoded += n;
        } else decoded += value[i];
    }
    return decoded;
}

// Mengambil nilai angka dari body JSON permintaan berdasarkan nama kunci.
int getInt(const string& body, const string& key) {
    regex pattern("\\\"" + key + "\\\"\\s*:\\s*(-?[0-9]+)");
    smatch match;
    if (!regex_search(body, match, pattern)) return 0;
    try { return stoi(match[1].str()); } catch (...) { return 0; }
}

// Menjalankan sebuah aksi pada Graph dan menangkap pesan yang dicetak ke cout,
// sehingga pesan yang sama dengan versi console bisa dikirim ke halaman web.
string captureOutput(function<void()> action) {
    ostringstream buffer;
    streambuf* old = cout.rdbuf(buffer.rdbuf());
    action();
    cout.rdbuf(old);
    return buffer.str();
}

// Membentuk respons JSON berisi pesan hasil (dan data tambahan, misalnya jalur DFS).
string jsonResponse(const string& message, bool ok = true, const string& extra = "") {
    return string("{\"ok\":") + (ok ? "true" : "false") + ",\"message\":\"" + jsonEscape(message) + "\""
           + (extra.empty() ? "" : "," + extra) + "}";
}

// Data Graph dan riwayat dalam bentuk JSON (dipakai frontend untuk menggambar peta)
string buildState(const Graph& map) {
    string s = "{\"locations\":[";
    int total = map.locationCount();
    for (int i = 0; i < total; ++i) {
        int id; string name;
        map.locationAt(i, id, name);
        if (i > 0) s += ",";
        s += "{\"id\":" + to_string(id) + ",\"name\":\"" + jsonEscape(name) + "\"}";
    }
    s += "],\"edges\":[";
    bool first = true;
    for (int i = 0; i < total; ++i) {
        int id; string name;
        map.locationAt(i, id, name);
        int destination;
        for (int e = 0; map.edgeAt(i, e, destination); ++e) {
            if (id < destination) {
                if (!first) s += ",";
                first = false;
                s += "[" + to_string(id) + "," + to_string(destination) + "]";
            }
        }
    }
    s += "],\"history\":[";
    int historyTotal = map.historyCount();
    for (int i = 1; i <= historyTotal; ++i) {
        string route;
        map.historyAt(i, route);
        if (i > 1) s += ",";
        s += "\"" + jsonEscape(route) + "\"";
    }
    s += "]}";
    return s;
}

// Membaca file dari folder public (HTML, CSS, JavaScript).
string readFile(const string& path) {
    ifstream file(path, ios::binary);
    if (!file) return "";
    ostringstream content; content << file.rdbuf(); return content.str();
}

// Menentukan tipe konten berdasarkan ekstensi file.
string mimeType(const string& path) {
    if (path.size() >= 5 && path.substr(path.size()-5) == ".html") return "text/html; charset=utf-8";
    if (path.size() >= 4 && path.substr(path.size()-4) == ".css") return "text/css; charset=utf-8";
    if (path.size() >= 3 && path.substr(path.size()-3) == ".js") return "application/javascript; charset=utf-8";
    return "text/plain; charset=utf-8";
}

// Mengirim seluruh data ke browser (soket bisa mengirim sebagian saja).
bool sendAll(socket_t client, const string& data) {
    size_t sent = 0;
    while (sent < data.size()) {
#ifdef _WIN32
        int n = send(client, data.data() + sent, static_cast<int>(data.size() - sent), 0);
#else
        ssize_t n = send(client, data.data() + sent, data.size() - sent, 0);
#endif
        if (n <= 0) return false;
        sent += static_cast<size_t>(n);
    }
    return true;
}

// Mengirim respons HTTP lengkap dengan header.
void respond(socket_t client, const string& body, const string& type, int status = 200) {
    string statusText = status == 200 ? "OK" : (status == 404 ? "Not Found" : "Bad Request");
    ostringstream header;
    header << "HTTP/1.1 " << status << " " << statusText << "\r\n"
           << "Content-Type: " << type << "\r\n"
           << "Content-Length: " << body.size() << "\r\n"
           << "Connection: close\r\n"
           << "Cache-Control: no-store\r\n\r\n";
    sendAll(client, header.str() + body);
}

// Menangani satu permintaan dari browser: membaca permintaan, memanggil fungsi Graph
// yang sesuai (/api/...), lalu mengirim respons. Permintaan GET lain dianggap permintaan file.
void handleClient(socket_t client, Graph& map) {
    string request;
    char chunk[4096];
    size_t headerEnd = string::npos;
    size_t contentLength = 0;
    while ((headerEnd = request.find("\r\n\r\n")) == string::npos) {
#ifdef _WIN32
        int n = recv(client, chunk, sizeof(chunk), 0);
#else
        ssize_t n = recv(client, chunk, sizeof(chunk), 0);
#endif
        if (n <= 0) return;
        request.append(chunk, static_cast<size_t>(n));
        if (request.size() > 65536) return;
    }
    string headers = request.substr(0, headerEnd);
    smatch lengthMatch;
    if (regex_search(headers, lengthMatch, regex("Content-Length:\\s*([0-9]+)", regex::icase)))
        contentLength = static_cast<size_t>(stoul(lengthMatch[1].str()));
    while (request.size() < headerEnd + 4 + contentLength) {
#ifdef _WIN32
        int n = recv(client, chunk, sizeof(chunk), 0);
#else
        ssize_t n = recv(client, chunk, sizeof(chunk), 0);
#endif
        if (n <= 0) return;
        request.append(chunk, static_cast<size_t>(n));
    }
    string body = request.substr(headerEnd + 4, contentLength);
    istringstream firstLine(request.substr(0, request.find("\r\n")));
    string method, path, protocol; firstLine >> method >> path >> protocol;
    size_t query = path.find('?'); if (query != string::npos) path.resize(query);

    if (method == "GET" && path.rfind("/api/", 0) == 0) {
        string output;
        if (path == "/api/state") { respond(client, buildState(map), "application/json"); return; }
        if (path == "/api/locations") output = captureOutput([&]{ map.displayLocations(); });
        else if (path == "/api/paths") output = captureOutput([&]{ map.displayPaths(); });
        else if (path == "/api/history") output = captureOutput([&]{ map.displayHistory(); });
        else { respond(client, jsonResponse("Endpoint tidak ditemukan.", false), "application/json", 404); return; }
        respond(client, jsonResponse(output), "application/json"); return;
    }
    if (method == "POST" && path.rfind("/api/", 0) == 0) {
        string output;
        string extra;
        if (path == "/api/add-location") {
            int id = getInt(body, "id"); string name = getString(body, "name");
            output = captureOutput([&]{ map.addLocation(id, name); });
        } else if (path == "/api/delete-location") {
            int id = getInt(body, "id"); output = captureOutput([&]{ map.deleteLocation(id); });
        } else if (path == "/api/search-location") {
            int id = getInt(body, "id"); output = captureOutput([&]{ map.searchLocation(id); });
        } else if (path == "/api/add-path") {
            int a = getInt(body, "source"), b = getInt(body, "destination");
            output = captureOutput([&]{ map.addPath(a, b); });
        } else if (path == "/api/delete-path") {
            int a = getInt(body, "source"), b = getInt(body, "destination");
            output = captureOutput([&]{ map.deletePath(a, b); });
        } else if (path == "/api/navigate") {
            int a = getInt(body, "start"), b = getInt(body, "destination");
            output = captureOutput([&]{ map.navigate(a, b); });
            int route[1000];
            int routeCount = map.getLastPath(route, 1000);
            extra = "\"path\":[";
            for (int i = 0; i < routeCount; ++i) extra += (i > 0 ? "," : "") + to_string(route[i]);
            extra += "]";
        } else if (path == "/api/delete-history") {
            int position = getInt(body, "position"); output = captureOutput([&]{ map.deleteHistory(position); });
        } else if (path == "/api/reset-history") {
            output = captureOutput([&]{ map.resetHistory(); });
        } else {
            respond(client, jsonResponse("Endpoint tidak ditemukan.", false), "application/json", 404); return;
        }
        respond(client, jsonResponse(output, true, extra), "application/json"); return;
    }

    if (method == "GET") {
        string relative = path == "/" ? "/index.html" : path;
        if (relative.find("..") != string::npos) { respond(client, "Not Found", "text/plain", 404); return; }
        string filePath = "public" + relative;
        string content = readFile(filePath);
        if (content.empty()) { respond(client, "File tidak ditemukan: " + relative, "text/plain", 404); return; }
        respond(client, content, mimeType(filePath)); return;
    }
    respond(client, jsonResponse("Request tidak didukung.", false), "application/json", 400);
}

// Menyiapkan server lokal (hanya 127.0.0.1:8080), mengisi data awal, lalu melayani permintaan satu per satu.
int main() {
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) { cerr << "Gagal menginisialisasi Winsock.\n"; return 1; }
#endif
    Graph map; captureOutput([&]{ seedMap(map); });
    socket_t serverSocket = socket(AF_INET, SOCK_STREAM, 0);
#ifdef _WIN32
    if (serverSocket == INVALID_SOCKET) { cerr << "Gagal membuat socket.\n"; WSACleanup(); return 1; }
#else
    if (serverSocket < 0) { cerr << "Gagal membuat socket.\n"; return 1; }
#endif
    int reuse = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));
    sockaddr_in address{}; address.sin_family = AF_INET; address.sin_port = htons(8080); address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(serverSocket, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0 || listen(serverSocket, 10) < 0) {
        cerr << "Port 8080 tidak dapat digunakan. Tutup aplikasi lain yang memakai port tersebut.\n";
        closeSocket(serverSocket);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }
    cout << "VALORANT Map Navigation berjalan di http://127.0.0.1:8080\n";
    cout << "Biarkan jendela server ini tetap terbuka selama aplikasi digunakan.\n";
    while (true) {
        sockaddr_in clientAddress{};
#ifdef _WIN32
        int clientLength = sizeof(clientAddress);
#else
        socklen_t clientLength = sizeof(clientAddress);
#endif
        socket_t client = accept(serverSocket, reinterpret_cast<sockaddr*>(&clientAddress), &clientLength);
#ifdef _WIN32
        if (client == INVALID_SOCKET) continue;
#else
        if (client < 0) continue;
#endif
        handleClient(client, map);
        closeSocket(client);
    }
    closeSocket(serverSocket);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
