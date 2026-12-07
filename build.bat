@echo off
cd /d "%~dp0"
where g++ >nul 2>nul
if errorlevel 1 (
  echo g++ tidak ditemukan. Install MinGW-w64 dan tambahkan folder bin ke PATH.
  pause
  exit /b 1
)
g++ -std=c++17 -O2 -Wall -Iinclude src/server.cpp src/Graph.cpp src/TravelHistory.cpp -o server.exe -lws2_32
if errorlevel 1 (
  echo Build gagal. Periksa pesan error di atas.
  pause
  exit /b 1
)
echo Build berhasil. Jalankan run.bat untuk membuka aplikasi.
pause
