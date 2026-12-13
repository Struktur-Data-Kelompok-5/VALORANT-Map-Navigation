// main.cpp
// Versi console dari aplikasi Map & Site Navigation.

#include <iostream>
#include <string>
#include <limits>
#include "Graph.h"

using namespace std;

// Membersihkan input yang salah agar menu tidak berulang tanpa henti.
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Meminta input angka dan mengulang sampai pengguna memasukkan angka yang valid.
int inputInteger(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "Input harus berupa angka.\n";
        clearInput();
    }
}

// Data awal: penyederhanaan map Ascent (nama area mengikuti callout map)
void initializeMap(Graph& map) {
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

// Menampilkan menu utama versi console.
void showMenu() {
    cout << "\n========================================\n";
    cout << "       VALORANT MAP NAVIGATION\n";
    cout << "========================================\n";
    cout << "1.  Map Information\n";
    cout << "2.  Add Location\n";
    cout << "3.  Delete Location\n";
    cout << "4.  Search Location\n";
    cout << "5.  Path Information\n";
    cout << "6.  Add Path\n";
    cout << "7.  Delete Path\n";
    cout << "8.  Navigation (DFS)\n";
    cout << "9.  Travel History\n";
    cout << "10. Delete One History\n";
    cout << "11. Reset History\n";
    cout << "0.  Exit\n";
    cout << "========================================\n";
}

// Program utama: membuat Graph, mengisi data awal, lalu memproses pilihan menu sampai pengguna keluar.
int main() {
    Graph map;
    initializeMap(map);

    int choice;
    do {
        showMenu();
        choice = inputInteger("Pilih menu: ");

        switch (choice) {
        case 1:
            map.displayLocations();
            break;
        case 2: {
            int id = inputInteger("Masukkan ID lokasi: ");
            string name;
            cout << "Masukkan nama lokasi: ";
            getline(cin, name);
            map.addLocation(id, name);
            break;
        }
        case 3: {
            int id = inputInteger("Masukkan ID lokasi yang dihapus: ");
            map.deleteLocation(id);
            break;
        }
        case 4: {
            int id = inputInteger("Masukkan ID lokasi yang dicari: ");
            map.searchLocation(id);
            break;
        }
        case 5:
            map.displayPaths();
            break;
        case 6: {
            int source = inputInteger("Masukkan ID lokasi awal: ");
            int destination = inputInteger("Masukkan ID lokasi tujuan: ");
            map.addPath(source, destination);
            break;
        }
        case 7: {
            int source = inputInteger("Masukkan ID lokasi pertama: ");
            int destination = inputInteger("Masukkan ID lokasi kedua: ");
            map.deletePath(source, destination);
            break;
        }
        case 8: {
            int start = inputInteger("Masukkan ID lokasi awal: ");
            int destination = inputInteger("Masukkan ID lokasi tujuan: ");
            map.navigate(start, destination);
            break;
        }
        case 9:
            map.displayHistory();
            break;
        case 10: {
            map.displayHistory();
            int position = inputInteger("Nomor riwayat yang dihapus: ");
            map.deleteHistory(position);
            break;
        }
        case 11:
            map.resetHistory();
            break;
        case 0:
            cout << "Terima kasih telah menggunakan VALORANT Map Navigation.\n";
            break;
        default:
            cout << "Pilihan tidak tersedia. Silakan coba lagi.\n";
        }
    } while (choice != 0);

    return 0;
}
