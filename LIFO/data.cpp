// ============================================================
// data.cpp  (PROGRES 2)
// Implementasi BST dan penyimpanan file
// Format file: kolom dipisah tanda '|'
// ============================================================
#include "data.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

NodeBST *rootBST = nullptr;

// ======================= BST =======================

void sisipBST(NodeBST *&root, const string &nis, NodeSiswa *siswa) {
    if (!root) {
        root = new NodeBST{nis, siswa, nullptr, nullptr};
    } else if (nis < root->nis) {
        sisipBST(root->kiri, nis, siswa);
    } else if (nis > root->nis) {
        sisipBST(root->kanan, nis, siswa);
    }
}

NodeSiswa *cariBST(NodeBST *root, const string &nis) {
    while (root) {
        if (nis == root->nis) return root->siswa;
        root = (nis < root->nis) ? root->kiri : root->kanan;
    }
    return nullptr;
}

void hapusBST(NodeBST *&root, const string &nis) {
    if (!root) return;
    if (nis < root->nis) {
        hapusBST(root->kiri, nis);
    } else if (nis > root->nis) {
        hapusBST(root->kanan, nis);
    } else if (!root->kiri) {
        NodeBST *hapus = root;
        root = root->kanan;
        delete hapus;
    } else if (!root->kanan) {
        NodeBST *hapus = root;
        root = root->kiri;
        delete hapus;
    } else {
        // dua anak: ganti dengan penerus inorder (terkecil di kanan)
        NodeBST *p = root->kanan;
        while (p->kiri) p = p->kiri;
        root->nis = p->nis;
        root->siswa = p->siswa;
        hapusBST(root->kanan, p->nis);
    }
}

void kosongkanBST(NodeBST *&root) {
    if (!root) return;
    kosongkanBST(root->kiri);
    kosongkanBST(root->kanan);
    delete root;
    root = nullptr;
}

void inorderBST(NodeBST *root, int &nomor) {
    if (!root) return;
    inorderBST(root->kiri, nomor);
    cout << nomor++ << ". " << root->nis << " - " << root->siswa->data.nama
         << " (" << root->siswa->data.kelas << ")\n";
    inorderBST(root->kanan, nomor);
}

// ======================= FILE =======================

static const char *FILE_KELAS = "kelas.txt";
static const char *FILE_SISWA = "siswa.txt";
static const char *FILE_ABSENSI = "absensi.txt";

bool simpanData() {
    ofstream fk(FILE_KELAS), fs(FILE_SISWA), fa(FILE_ABSENSI);
    if (!fk || !fs || !fa) return false;

    for (NodeKelas *k = daftarKelas.head; k; k = k->next) {
        fk << k->data.kode << '|' << k->data.nama << '\n';
        for (NodeSiswa *s = k->daftarSiswa.head; s; s = s->next) {
            fs << s->data.nis << '|' << s->data.nama << '|' << s->data.kelas << '|'
               << s->data.jenisKelamin << '|' << s->data.alamat << '\n';
            for (NodeAbsensi *a = s->riwayat.head; a; a = a->next)
                fa << a->data.nis << '|' << a->data.tanggal << '|' << a->data.status << '\n';
        }
    }
    return true;
}

bool muatData() {
    ifstream fk(FILE_KELAS);
    if (!fk) return false;

    string baris;
    int jumlahKelas = 0, jumlahSiswa = 0, jumlahAbsensi = 0;

    // --- kelas ---
    while (getline(fk, baris)) {
        stringstream ss(baris);
        Kelas k;
        getline(ss, k.kode, '|');
        getline(ss, k.nama);
        if (k.kode.empty() || k.nama.empty() || cariKelas(daftarKelas, k.kode)) continue;
        tambahNodeKelas(daftarKelas, k);
        jumlahKelas++;
    }

    // --- siswa ---
    ifstream fs(FILE_SISWA);
    while (fs && getline(fs, baris)) {
        stringstream ss(baris);
        Siswa s;
        getline(ss, s.nis, '|');
        getline(ss, s.nama, '|');
        getline(ss, s.kelas, '|');
        getline(ss, s.jenisKelamin, '|');
        getline(ss, s.alamat);
        NodeKelas *k = cariKelas(daftarKelas, s.kelas);
        if (s.nis.empty() || !k || cariBST(rootBST, s.nis)) continue;
        NodeSiswa *n = tambahNodeSiswa(k->daftarSiswa, s);
        sisipBST(rootBST, s.nis, n);
        jumlahSiswa++;
    }

    // --- absensi ---
    ifstream fa(FILE_ABSENSI);
    while (fa && getline(fa, baris)) {
        stringstream ss(baris);
        Absensi a;
        getline(ss, a.nis, '|');
        getline(ss, a.tanggal, '|');
        getline(ss, a.status);
        NodeSiswa *s = cariBST(rootBST, a.nis);
        if (!s || cariAbsensi(s->riwayat, a.tanggal)) continue;
        tambahNodeAbsensi(s->riwayat, a);
        jumlahAbsensi++;
    }

    cout << "Data dimuat: " << jumlahKelas << " kelas, " << jumlahSiswa
         << " siswa, " << jumlahAbsensi << " absensi.\n";
    return true;
}

void bersihkanSemua() {
    kosongkanBST(rootBST);
    kosongkanKelas(daftarKelas);
    kosongkanStack(stackUndo);
}
