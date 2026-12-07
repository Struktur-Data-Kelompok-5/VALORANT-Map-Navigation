# VALORANT Map Navigation

Replikasi mekanik game **VALORANT: Map & Site Navigation** dalam bentuk aplikasi C++ (console dan GUI berbasis web). Proyek ini dibuat untuk Tugas Besar mata kuliah **Struktur Data**, Program Studi S1 Sains Data, Fakultas Informatika, Universitas Telkom (Semester Ganjil 2026/2027).

## Deskripsi Proyek

Pada VALORANT, setiap map terdiri dari beberapa area penting seperti Attacker Spawn, Defender Spawn, jalur penghubung, dan site. Area-area tersebut saling terhubung sehingga pemain dapat berpindah dari satu area ke area lain melalui jalur yang tersedia.

Aplikasi ini menyederhanakan mekanik tersebut menjadi simulasi navigasi: pengguna mengelola lokasi dan jalur pada map, menentukan lokasi awal dan tujuan, lalu program mencari salah satu jalur yang menghubungkan keduanya dan mencatatnya sebagai riwayat perjalanan. Data lokasi pada program hanya contoh penyederhanaan dan bukan tata letak resmi map VALORANT tertentu.

## Fitur

| Fitur | Keterangan |
|---|---|
| Map Information | Menampilkan seluruh lokasi pada map |
| Add Location | Menambah lokasi baru (ID unik dan nama) |
| Delete Location | Menghapus lokasi beserta seluruh jalur yang terhubung dengannya |
| Search Location | Mencari lokasi berdasarkan ID |
| Path Information | Menampilkan daftar jalur (adjacency list) tiap lokasi |
| Add Path | Menambah jalur dua arah antara dua lokasi |
| Delete Path | Menghapus jalur antara dua lokasi |
| Navigation (DFS) | Mencari salah satu jalur dari lokasi awal ke tujuan memakai Depth First Search |
| Travel History | Menampilkan riwayat perjalanan secara berurutan |
| Delete One History | Menghapus satu riwayat berdasarkan nomor |
| Reset History | Menghapus seluruh riwayat perjalanan |

Fitur tambahan versi GUI: peta digambar dari data Graph (node dan garis) sehingga ikut berubah saat lokasi atau jalur ditambah/dihapus, lokasi dapat dipilih dengan klik, dan jalur hasil DFS disorot merah pada peta.

## Struktur Data

### Graph (nonlinier) dengan adjacency list
- **Vertex** menyimpan `id`, `name`, pointer `firstEdge` (awal daftar jalur), dan pointer `next` (vertex berikutnya).
- **Edge** menyimpan `destinationId` dan pointer `next` (edge berikutnya).
- Setiap lokasi menjadi vertex dan setiap jalur menjadi edge. Jalur bersifat dua arah, sehingga satu jalur disimpan sebagai dua edge.
- Graph dipilih karena satu lokasi dapat terhubung ke banyak lokasi lain dan hubungan antar lokasi tidak membentuk urutan linear.

### Singly Linked List (linier)
- **HistoryNode** menyimpan `route` (teks rute perjalanan) dan pointer `next`.
- Digunakan untuk riwayat perjalanan karena jumlah riwayat berubah selama program berjalan. Struktur ini bisa bertambah dan berkurang tanpa menentukan kapasitas sejak awal. Penambahan dilakukan di belakang (pointer `tail`) dan riwayat ditampilkan sesuai urutan perjalanan.

### Algoritma: Depth First Search (DFS)
DFS menelusuri lokasi yang terhubung mulai dari lokasi awal sampai menemukan lokasi tujuan, dengan menandai lokasi yang sudah dikunjungi dan mencatat parent untuk menyusun ulang jalur. Hasilnya adalah **salah satu** jalur yang ada, **bukan jaminan jalur terpendek**.

Seluruh struktur data diimplementasikan manual dengan pointer, tanpa container atau library siap pakai untuk ADT maupun proses pencarian.

## Daftar Operasi

**Graph** (`Graph.h` / `Graph.cpp`): `addLocation`, `deleteLocation`, `searchLocation`, `displayLocations`, `addPath`, `deletePath`, `displayPaths`, `navigate` (memakai `dfs`).

**Singly Linked List** (`TravelHistory.h` / `TravelHistory.cpp`): `add`, `display`, `deleteAt`, `clear`, `isEmpty`.

**Subprogram tambahan:** `navigate` (menjalankan DFS, menyusun jalur, mencatat riwayat), `dfs`, `getMaximumId`, `removeEdgesTo`, dan `edgeExists`.

**Fungsi bantu GUI** (tidak mencetak ke console): `locationCount`, `locationAt`, `edgeAt`, `getLastPath`, `historyCount`, `historyAt`. Fungsi ini dipakai server untuk mengirim data Graph dan riwayat ke tampilan web.

## Data Awal

Data awal adalah penyederhanaan map **Ascent** (nama area mengikuti callout pada map, hubungan antar area disederhanakan). Data ini hanya contoh simulasi dan bukan tata letak resmi.

| ID | Lokasi |
|---|---|
| 1 | Attacker Spawn |
| 2 | A Main |
| 3 | A Site |
| 4 | A Lobby |
| 5 | Mid Top |
| 6 | Mid Courtyard |
| 7 | Mid Market |
| 8 | B Main |
| 9 | B Site |
| 10 | Defender Spawn |

Jalur (dua arah): 1-2, 2-3, 3-4, 1-5, 5-6, 4-6, 6-7, 7-9, 1-8, 8-9, 7-10, 3-10.

Data hanya disimpan di memori selama program berjalan dan hilang saat program ditutup.
## Struktur Folder

```text
VALORANT-Map-Navigation/
├── include/
│   ├── Graph.h
│   └── TravelHistory.h
├── src/
│   ├── Graph.cpp
│   ├── TravelHistory.cpp
│   ├── main.cpp          # versi console
│   └── server.cpp        # server lokal untuk GUI web
├── public/
│   ├── index.html        # halaman GUI
│   ├── style.css
│   └── app.js
├── .vscode/
│   └── tasks.json
├── build.bat
├── run.bat
├── .gitignore
└── README.md
```

## Persyaratan

- Compiler C++ yang mendukung C++17 (contoh: g++ / MinGW).
- Versi GUI web: Windows 10/11 dengan MinGW-w64 g++ dan browser (Chrome, Edge, atau Firefox). Tidak perlu library tambahan.
- Visual Studio Code (opsional, tersedia task build di `.vscode/tasks.json`).

## Cara Menjalankan

Jalankan semua perintah dari folder utama project.

### Versi Console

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

Pilih menu dengan memasukkan angka, lalu ikuti instruksi input pada layar. Contoh navigasi: pilih menu `8`, masukkan ID awal `1` dan ID tujuan `6`, lalu program menampilkan jalur dan menyimpannya ke riwayat (menu `9`).

### Versi GUI (Web)

Cara paling mudah: klik dua kali `run.bat`. Script akan meng-compile server dan membuka browser ke **http://127.0.0.1:8080**. Biarkan jendela server tetap terbuka selama GUI dipakai, dan tutup dengan Ctrl+C.

Atau manual dari terminal:

```bash
g++ -std=c++17 -O2 -Iinclude src/server.cpp src/Graph.cpp src/TravelHistory.cpp -o server.exe -lws2_32
.\server.exe
```

Lalu buka http://127.0.0.1:8080 di browser.

Cara penggunaan:
1. **Lokasi:** isi ID dan nama (atau klik lokasi pada peta), lalu tekan Tambah, Hapus, atau Cari. Tombol Daftar Lokasi menampilkan daftar lokasi pada kotak keluaran.
2. **Jalur dan Navigasi:** pilih lokasi pada pilihan *Dari* dan *Ke*, lalu tekan Tambah Jalur, Hapus Jalur, atau Cari Jalur (DFS). Jalur hasil DFS disorot merah pada peta dan dicatat ke riwayat. Tombol Daftar Jalur menampilkan adjacency list.
3. **Riwayat:** isi nomor lalu tekan Hapus Riwayat Nomor, atau tekan Reset Riwayat untuk menghapus semuanya.
4. Pesan hasil setiap aksi muncul pada kotak Keluaran Program.

Cara kerja singkat: browser mengirim permintaan ke server lokal (`/api/...`), server menjalankan operasi pada objek `Graph` dan `TravelHistory` (C++), lalu mengirim hasilnya kembali. Server hanya bisa diakses dari komputer sendiri (127.0.0.1).

## Anggota Kelompok (Kelompok 5)

| Nama | NIM |
|---|---|
| Leviana Secillia | 109102500001 |
| Dilli Pandhodho Putro Haryono | 109102530001 |
| Fauziah Istiqomah | 109102530004 |

Dosen pengampu: Diah Septiana, S.Kom., M.C.S.(AI).

## Catatan

- Program fokus pada simulasi navigasi antar lokasi, bukan replikasi seluruh fitur game VALORANT.
- Jalur hasil DFS adalah salah satu jalur yang ditemukan, belum tentu yang terpendek.
- Penambahan jalur yang sama, jalur ke lokasi itu sendiri, dan ID lokasi yang sudah dipakai ditolak oleh program.
