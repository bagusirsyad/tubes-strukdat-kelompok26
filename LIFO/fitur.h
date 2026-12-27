// ============================================================
// fitur.h  (PROGRES 2)
// CRUD siswa, pencarian, CRUD absensi, undo, dan laporan
// ============================================================
#ifndef FITUR_H
#define FITUR_H

#include "struktur.h"

// ---------- Siswa ----------
void tambahSiswa();
void lihatSiswa();
void editSiswa();
void hapusSiswa();

// ---------- Pencarian ----------
void cariSiswaNIS();        // memakai BST
void cariSiswaNama();       // menelusuri multi linked list
void lihatSiswaTerurut();   // inorder BST

// ---------- Absensi ----------
void catatAbsensi();
void lihatAbsensi();
void editAbsensi();
void hapusAbsensi();
void tampilRiwayatSiswa(const NodeSiswa *s);

// ---------- Undo ----------
void undoHapus();

// ---------- Laporan ----------
void rekapKeseluruhan();
void rekapHarian();
void rekapPerKelas();

#endif
