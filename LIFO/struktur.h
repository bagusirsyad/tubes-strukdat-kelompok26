// ============================================================
// struktur.h  (PROGRES 2)
// Multi Linked List: Kelas -> Siswa -> Riwayat Absensi
// Semua level memakai Doubly Linked List. Ditambah Stack undo.
// ============================================================
#ifndef STRUKTUR_H
#define STRUKTUR_H

#include <string>
using namespace std;

// ---------------- LEVEL 3: ABSENSI ----------------
struct Absensi {
    string nis;
    string tanggal;        // format DD-MM-YYYY
    string status;         // Hadir / Izin / Sakit / Alpa
};

struct NodeAbsensi {
    Absensi data;
    NodeAbsensi *next = nullptr;
    NodeAbsensi *prev = nullptr;
};

struct ListAbsensi {
    NodeAbsensi *head = nullptr;
    NodeAbsensi *tail = nullptr;
    int jumlah = 0;
};

// ---------------- LEVEL 2: SISWA ----------------
struct Siswa {
    string nis;
    string nama;
    string kelas;          // kode kelas
    string jenisKelamin;   // "Laki-laki" / "Perempuan"
    string alamat;
};

struct NodeSiswa {
    Siswa data;
    ListAbsensi riwayat;   // anak: list riwayat absensi siswa ini
    NodeSiswa *next = nullptr;
    NodeSiswa *prev = nullptr;
};

struct ListSiswa {
    NodeSiswa *head = nullptr;
    NodeSiswa *tail = nullptr;
    int jumlah = 0;
};

// ---------------- LEVEL 1: KELAS ----------------
struct Kelas {
    string kode;
    string nama;
};

struct NodeKelas {
    Kelas data;
    ListSiswa daftarSiswa; // anak: list siswa di kelas ini
    NodeKelas *next = nullptr;
    NodeKelas *prev = nullptr;
};

struct ListKelas {
    NodeKelas *head = nullptr;
    NodeKelas *tail = nullptr;
    int jumlah = 0;
};

// ---------------- STACK UNDO ----------------
enum JenisUndo { UNDO_SISWA = 1, UNDO_ABSENSI = 2 };

struct NodeUndo {
    int jenis = 0;
    Siswa siswa;                 // dipakai jika UNDO_SISWA
    Absensi absensi;             // dipakai jika UNDO_ABSENSI
    ListAbsensi absensiTerkait;  // absensi milik siswa yang ikut terhapus
    NodeUndo *next = nullptr;
};

struct Stack {
    NodeUndo *top = nullptr;
    int jumlah = 0;
};

// ---------------- DATA GLOBAL ----------------
extern ListKelas daftarKelas;
extern Stack stackUndo;

// ---------------- OPERASI DLL KELAS ----------------
void tambahNodeKelas(ListKelas &l, const Kelas &k);
NodeKelas *cariKelas(const ListKelas &l, const string &kode);
void hapusNodeKelas(ListKelas &l, NodeKelas *n);
void kosongkanKelas(ListKelas &l);

// ---------------- OPERASI DLL SISWA ----------------
NodeSiswa *tambahNodeSiswa(ListSiswa &l, const Siswa &s);   // mengembalikan node baru
void lepasNodeSiswa(ListSiswa &l, NodeSiswa *n);            // putuskan dari list (tanpa delete)
void sambungNodeSiswa(ListSiswa &l, NodeSiswa *n);          // sambung ke akhir list
void hapusNodeSiswa(ListSiswa &l, NodeSiswa *n);            // lepas + hapus beserta riwayatnya
void kosongkanSiswa(ListSiswa &l);

// ---------------- OPERASI DLL ABSENSI ----------------
void tambahNodeAbsensi(ListAbsensi &l, const Absensi &a);
// cari berdasarkan tanggal; 'kecuali' = node yang diabaikan (untuk edit)
NodeAbsensi *cariAbsensi(const ListAbsensi &l, const string &tanggal,
                         const NodeAbsensi *kecuali = nullptr);
NodeAbsensi *ambilNodeKe(const ListAbsensi &l, int nomor);   // nomor mulai dari 1
void hapusNodeAbsensi(ListAbsensi &l, NodeAbsensi *n);
void kosongkanAbsensi(ListAbsensi &l);

// ---------------- OPERASI STACK ----------------
bool stackKosong(const Stack &s);
void pushUndo(Stack &s, NodeUndo *n);
NodeUndo *popUndo(Stack &s);
void hapusNodeUndo(NodeUndo *n);
void kosongkanStack(Stack &s);

#endif
