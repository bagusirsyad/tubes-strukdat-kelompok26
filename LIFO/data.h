// ============================================================
// data.h  (PROGRES 2)
// Binary Search Tree (pencarian siswa berdasarkan NIS)
// dan penyimpanan data ke file (fstream)
// ============================================================
#ifndef DATA_H
#define DATA_H

#include "struktur.h"
#include <string>
using namespace std;

// ---------------- BINARY SEARCH TREE ----------------
struct NodeBST {
    string nis;
    NodeSiswa *siswa;      // penunjuk ke node siswa di multi linked list
    NodeBST *kiri;
    NodeBST *kanan;
};

extern NodeBST *rootBST;

void sisipBST(NodeBST *&root, const string &nis, NodeSiswa *siswa);
NodeSiswa *cariBST(NodeBST *root, const string &nis);
void hapusBST(NodeBST *&root, const string &nis);
void kosongkanBST(NodeBST *&root);
void inorderBST(NodeBST *root, int &nomor);   // tampil terurut NIS

// ---------------- FILE ----------------
bool simpanData();     // kelas.txt, siswa.txt, absensi.txt
bool muatData();       // false jika belum ada file kelas.txt
void bersihkanSemua(); // bebaskan seluruh memori

#endif
