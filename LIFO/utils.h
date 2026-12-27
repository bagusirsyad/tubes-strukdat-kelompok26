// ============================================================
// utils.h  (PROGRES 2)
// Validasi input, validasi tanggal, dan tampilan menu
// ============================================================
#ifndef UTILS_H
#define UTILS_H

#include <string>
using namespace std;

// ---------- Validasi & input ----------
string trim(const string &s);
bool validTanggal(const string &tgl);                       // DD-MM-YYYY
int inputAngka(const string &prompt, int minimal, int maksimal);
string inputTeks(const string &prompt);                     // tidak kosong, tanpa '|'
string inputKode(const string &prompt);                     // NIS / kode kelas, tanpa spasi
string inputTanggal(const string &prompt);                  // sudah tervalidasi
bool inputYaTidak(const string &prompt);                    // y / n

// ---------- Tampilan menu ----------
void menuUtama();
void menuKelas();
void menuSiswa();
void menuAbsensi();
void menuPencarian();
void menuRiwayat();
void menuLaporan();

#endif
