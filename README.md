# VALORANT Map Navigation

Program console untuk simulasi navigasi lokasi pada map VALORANT.

## Struktur data
- **Graph** menggunakan adjacency list untuk menyimpan lokasi (vertex) dan jalur (edge).
- **Singly Linked List** untuk menyimpan riwayat perjalanan.
- **Depth First Search (DFS)** untuk mencari salah satu jalur dari lokasi awal ke tujuan.

## Struktur folder
```text
VALORANT-Map-Navigation/
├── include/
│   ├── Graph.h
│   └── TravelHistory.h
├── src/
│   ├── Graph.cpp
│   ├── TravelHistory.cpp
│   └── main.cpp
├── .vscode/
│   └── tasks.json
└── README.md
```

## Persyaratan
- Compiler C++ yang mendukung C++17 (contoh: g++).
- Visual Studio Code (opsional).

## Compile dari terminal
Jalankan dari folder utama project:

```bash
g++ -std=c++17 -Iinclude src/main.cpp src/Graph.cpp src/TravelHistory.cpp -o valorant
```

Windows:
```bash
valorant.exe
```

Linux/macOS:
```bash
./valorant
```

## Catatan
Data map contoh dibuat saat program dijalankan dan disimpan di memori. Data tidak disimpan permanen setelah program ditutup.
