// ============================================================
// fitur.cpp  (PROGRES 2)
// CRUD siswa, pencarian, CRUD absensi, undo (Stack), dan laporan
// ============================================================
#include "fitur.h"
#include "kelas.h"
#include "data.h"
#include "utils.h"
#include <iostream>
#include <iomanip>
#include <cctype>
using namespace std;

// ======================= BANTUAN =======================

static string pilihJenisKelamin() {
    cout << "Jenis Kelamin:\n1. Laki-laki\n2. Perempuan\n";
    return inputAngka("Pilihan : ", 1, 2) == 1 ? "Laki-laki" : "Perempuan";
}

static string pilihStatus() {
    cout << "\nPilih Status:\n";
    cout << "1. Hadir\n2. Izin\n3. Sakit\n4. Alpa\n";
    switch (inputAngka("Pilihan : ", 1, 4)) {
        case 1: return "Hadir";
        case 2: return "Izin";
        case 3: return "Sakit";
        default: return "Alpa";
    }
}

static string huruf_kecil(string s) {
    for (char &c : s) c = (char)tolower((unsigned char)c);
    return s;
}

static void tampilSiswa(const NodeSiswa *s) {
    cout << "NIS           : " << s->data.nis << endl;
    cout << "Nama          : " << s->data.nama << endl;
    cout << "Kelas         : " << s->data.kelas << endl;
    cout << "Jenis Kelamin : " << s->data.jenisKelamin << endl;
    cout << "Alamat        : " << s->data.alamat << endl;
}

// Hitungan status absensi
struct Hitung {
    int hadir = 0, izin = 0, sakit = 0, alpa = 0;
    int total() const { return hadir + izin + sakit + alpa; }
    double persen() const { return total() > 0 ? hadir * 100.0 / total() : 0.0; }
};

static void tambahHitung(Hitung &h, const string &status) {
    if (status == "Hadir") h.hadir++;
    else if (status == "Izin") h.izin++;
    else if (status == "Sakit") h.sakit++;
    else if (status == "Alpa") h.alpa++;
}

static Hitung hitungSiswa(const NodeSiswa *s) {
    Hitung h;
    for (NodeAbsensi *a = s->riwayat.head; a; a = a->next) tambahHitung(h, a->data.status);
    return h;
}

static Hitung hitungKelas(const NodeKelas *k) {
    Hitung h;
    for (NodeSiswa *s = k->daftarSiswa.head; s; s = s->next)
        for (NodeAbsensi *a = s->riwayat.head; a; a = a->next) tambahHitung(h, a->data.status);
    return h;
}

static void cetakRingkasan(const Hitung &h) {
    cout << fixed << setprecision(1);
    cout << "Hadir         : " << h.hadir << endl;
    cout << "Izin          : " << h.izin << endl;
    cout << "Sakit         : " << h.sakit << endl;
    cout << "Alpa          : " << h.alpa << endl;
    cout << "Total absensi : " << h.total() << endl;
    cout << "Persentase kehadiran: " << h.persen() << "%\n";
}

static void cetakTabelSiswa(const NodeKelas *k) {
    cout << left << setw(12) << "NIS" << setw(18) << "Nama"
         << setw(4) << "H" << setw(4) << "I" << setw(4) << "S"
         << setw(4) << "A" << setw(7) << "Total" << "% Hadir\n";
    cout << "-------------------------------------------------------\n";
    cout << fixed << setprecision(1);
    for (NodeSiswa *s = k->daftarSiswa.head; s; s = s->next) {
        Hitung h = hitungSiswa(s);
        cout << left << setw(12) << s->data.nis
             << setw(18) << s->data.nama.substr(0, 17)
             << setw(4) << h.hadir << setw(4) << h.izin << setw(4) << h.sakit
             << setw(4) << h.alpa << setw(7) << h.total() << h.persen() << "%\n";
    }
}

// ======================= SISWA =======================

void tambahSiswa() {
    cout << "\n=== TAMBAH SISWA ===\n";
    if (daftarKelas.jumlah == 0) {
        cout << "Belum ada kelas! Tambahkan kelas dulu di menu Kelola Kelas.\n";
        return;
    }

    Siswa s;
    s.nis = inputKode("Masukkan NIS : ");

    if (cariBST(rootBST, s.nis)) {
        cout << "NIS sudah terdaftar! Data tidak ditambahkan.\n";
        return;
    }

    s.nama = inputTeks("Nama         : ");

    tampilKodeKelas();
    NodeKelas *k = nullptr;
    while (!k) {
        s.kelas = inputKode("Kode kelas   : ");
        k = cariKelas(daftarKelas, s.kelas);
        if (!k) cout << "Kode kelas tidak ditemukan!\n";
    }

    s.jenisKelamin = pilihJenisKelamin();
    s.alamat = inputTeks("Alamat       : ");

    NodeSiswa *baru = tambahNodeSiswa(k->daftarSiswa, s);   // masuk ke list kelas
    sisipBST(rootBST, s.nis, baru);                          // masuk ke BST
    cout << "\nData siswa berhasil ditambahkan!\n";
}

void lihatSiswa() {
    cout << "\n=== DAFTAR SISWA ===\n";
    int total = 0;
    for (NodeKelas *k = daftarKelas.head; k; k = k->next) {
        if (k->daftarSiswa.jumlah == 0) continue;
        cout << "\nKelas " << k->data.nama << " (" << k->data.kode << ")\n";
        for (NodeSiswa *s = k->daftarSiswa.head; s; s = s->next) {
            cout << "  " << left << setw(12) << s->data.nis << setw(20) << s->data.nama
                 << setw(12) << s->data.jenisKelamin << s->data.alamat << endl;
            total++;
        }
    }
    if (total == 0) cout << "Belum ada data siswa.\n";
    else cout << "\nTotal siswa: " << total << endl;
}

void editSiswa() {
    cout << "\n=== EDIT SISWA ===\n";
    string nis = inputKode("Masukkan NIS yang ingin diedit: ");
    NodeSiswa *n = cariBST(rootBST, nis);

    if (!n) {
        cout << "Data siswa tidak ditemukan!\n";
        return;
    }

    cout << "Mengedit: " << n->data.nama << " (NIS tidak dapat diubah)\n";
    n->data.nama = inputTeks("Nama baru    : ");
    n->data.jenisKelamin = pilihJenisKelamin();
    n->data.alamat = inputTeks("Alamat baru  : ");

    if (inputYaTidak("Pindah kelas? (y/n): ")) {
        tampilKodeKelas();
        NodeKelas *tujuan = nullptr;
        string kode;
        while (!tujuan) {
            kode = inputKode("Kode kelas baru : ");
            tujuan = cariKelas(daftarKelas, kode);
            if (!tujuan) cout << "Kode kelas tidak ditemukan!\n";
        }

        if (kode != n->data.kelas) {
            NodeKelas *asal = cariKelas(daftarKelas, n->data.kelas);
            lepasNodeSiswa(asal->daftarSiswa, n);    // putus dari kelas lama
            n->data.kelas = kode;
            sambungNodeSiswa(tujuan->daftarSiswa, n); // sambung ke kelas baru
            cout << "Siswa dipindah ke kelas " << tujuan->data.nama << ".\n";
        }
    }

    cout << "\nData siswa berhasil diedit!\n";
}

void hapusSiswa() {
    cout << "\n=== HAPUS SISWA ===\n";
    string nis = inputKode("Masukkan NIS yang ingin dihapus: ");
    NodeSiswa *n = cariBST(rootBST, nis);

    if (!n) {
        cout << "Data siswa tidak ditemukan!\n";
        return;
    }

    if (!inputYaTidak("Hapus " + n->data.nama + " beserta absensinya? (y/n): ")) {
        cout << "Penghapusan dibatalkan.\n";
        return;
    }

    // simpan siswa + riwayat absensinya ke stack agar bisa di-undo
    NodeUndo *u = new NodeUndo;
    u->jenis = UNDO_SISWA;
    u->siswa = n->data;
    for (NodeAbsensi *a = n->riwayat.head; a; a = a->next)
        tambahNodeAbsensi(u->absensiTerkait, a->data);
    int jumlahAbsensi = n->riwayat.jumlah;

    NodeKelas *k = cariKelas(daftarKelas, n->data.kelas);
    hapusBST(rootBST, nis);
    hapusNodeSiswa(k->daftarSiswa, n);   // riwayat ikut terhapus
    pushUndo(stackUndo, u);

    cout << "\nSiswa dihapus beserta " << jumlahAbsensi
         << " catatan absensinya. (Bisa di-undo)\n";
}

// ======================= PENCARIAN =======================

void cariSiswaNIS() {
    cout << "\n=== CARI SISWA BERDASARKAN NIS (BST) ===\n";
    string nis = inputKode("Masukkan NIS: ");
    NodeSiswa *s = cariBST(rootBST, nis);

    if (!s) {
        cout << "Siswa dengan NIS " << nis << " tidak ditemukan.\n";
        return;
    }

    cout << "\nSiswa ditemukan:\n";
    tampilSiswa(s);
}

void cariSiswaNama() {
    cout << "\n=== CARI SISWA BERDASARKAN NAMA ===\n";
    string kunci = huruf_kecil(inputTeks("Masukkan nama (boleh sebagian): "));

    int ditemukan = 0;
    for (NodeKelas *k = daftarKelas.head; k; k = k->next) {
        for (NodeSiswa *s = k->daftarSiswa.head; s; s = s->next) {
            if (huruf_kecil(s->data.nama).find(kunci) == string::npos) continue;
            cout << "\nHasil ke-" << ++ditemukan << endl;
            tampilSiswa(s);
        }
    }

    if (ditemukan == 0) cout << "Tidak ada siswa dengan nama tersebut.\n";
    else cout << "\nDitemukan " << ditemukan << " siswa.\n";
}

void lihatSiswaTerurut() {
    cout << "\n=== DAFTAR SISWA TERURUT NIS (INORDER BST) ===\n";
    if (!rootBST) {
        cout << "Belum ada data siswa.\n";
        return;
    }
    int nomor = 1;
    inorderBST(rootBST, nomor);
}

// ======================= ABSENSI =======================

void tampilRiwayatSiswa(const NodeSiswa *s) {
    if (s->riwayat.jumlah == 0) {
        cout << "Belum ada absensi.\n";
        return;
    }
    int no = 1;
    for (NodeAbsensi *a = s->riwayat.head; a; a = a->next)
        cout << no++ << ". " << a->data.tanggal << "  " << a->data.status << endl;
}

void catatAbsensi() {
    cout << "\n=== CATAT ABSENSI ===\n";
    string nis = inputKode("Masukkan NIS siswa: ");
    NodeSiswa *s = cariBST(rootBST, nis);

    if (!s) {
        cout << "NIS tidak ditemukan!\n";
        return;
    }

    cout << "Nama    : " << s->data.nama << endl;
    cout << "Kelas   : " << s->data.kelas << endl;

    Absensi a;
    a.nis = nis;
    a.tanggal = inputTanggal("Tanggal (DD-MM-YYYY) : ");

    if (cariAbsensi(s->riwayat, a.tanggal)) {
        cout << "Siswa ini sudah diabsen pada tanggal tersebut!\n";
        return;
    }

    a.status = pilihStatus();
    tambahNodeAbsensi(s->riwayat, a);
    cout << "\nAbsensi berhasil dicatat!\n";
}

void lihatAbsensi() {
    cout << "\n=== LIHAT ABSENSI SISWA ===\n";
    string nis = inputKode("Masukkan NIS siswa: ");
    NodeSiswa *s = cariBST(rootBST, nis);

    if (!s) {
        cout << "NIS tidak ditemukan!\n";
        return;
    }

    cout << "Nama : " << s->data.nama << endl;
    tampilRiwayatSiswa(s);
}

void editAbsensi() {
    cout << "\n=== EDIT ABSENSI ===\n";
    string nis = inputKode("Masukkan NIS siswa: ");
    NodeSiswa *s = cariBST(rootBST, nis);

    if (!s) {
        cout << "NIS tidak ditemukan!\n";
        return;
    }
    if (s->riwayat.jumlah == 0) {
        cout << "Siswa ini belum punya absensi.\n";
        return;
    }

    cout << "Nama : " << s->data.nama << endl;
    tampilRiwayatSiswa(s);
    int nomor = inputAngka("\nNomor absensi yang ingin diedit: ", 1, s->riwayat.jumlah);
    NodeAbsensi *n = ambilNodeKe(s->riwayat, nomor);

    string tanggalBaru = inputTanggal("Tanggal baru (DD-MM-YYYY) : ");
    if (cariAbsensi(s->riwayat, tanggalBaru, n)) {
        cout << "Siswa ini sudah diabsen pada tanggal tersebut! Edit dibatalkan.\n";
        return;
    }

    n->data.tanggal = tanggalBaru;
    n->data.status = pilihStatus();
    cout << "\nData absensi berhasil diedit!\n";
}

void hapusAbsensi() {
    cout << "\n=== HAPUS ABSENSI ===\n";
    string nis = inputKode("Masukkan NIS siswa: ");
    NodeSiswa *s = cariBST(rootBST, nis);

    if (!s) {
        cout << "NIS tidak ditemukan!\n";
        return;
    }
    if (s->riwayat.jumlah == 0) {
        cout << "Siswa ini belum punya absensi.\n";
        return;
    }

    cout << "Nama : " << s->data.nama << endl;
    tampilRiwayatSiswa(s);
    int nomor = inputAngka("\nNomor absensi yang ingin dihapus: ", 1, s->riwayat.jumlah);
    NodeAbsensi *n = ambilNodeKe(s->riwayat, nomor);

    NodeUndo *u = new NodeUndo;
    u->jenis = UNDO_ABSENSI;
    u->absensi = n->data;

    hapusNodeAbsensi(s->riwayat, n);
    pushUndo(stackUndo, u);

    cout << "\nData absensi berhasil dihapus! (Bisa di-undo)\n";
}

// ======================= UNDO (STACK) =======================

void undoHapus() {
    cout << "\n=== UNDO HAPUS TERAKHIR ===\n";
    if (stackKosong(stackUndo)) {
        cout << "Tidak ada aksi hapus yang bisa dibatalkan.\n";
        return;
    }

    NodeUndo *u = popUndo(stackUndo);

    if (u->jenis == UNDO_SISWA) {
        NodeKelas *k = cariKelas(daftarKelas, u->siswa.kelas);
        if (!k) {
            cout << "Gagal undo: kelas " << u->siswa.kelas << " sudah tidak ada.\n";
        } else if (cariBST(rootBST, u->siswa.nis)) {
            cout << "Gagal undo: NIS " << u->siswa.nis << " sudah dipakai siswa lain.\n";
        } else {
            NodeSiswa *n = tambahNodeSiswa(k->daftarSiswa, u->siswa);
            sisipBST(rootBST, u->siswa.nis, n);
            int kembali = 0;
            for (NodeAbsensi *a = u->absensiTerkait.head; a; a = a->next) {
                tambahNodeAbsensi(n->riwayat, a->data);
                kembali++;
            }
            cout << "Siswa " << u->siswa.nama << " dikembalikan beserta "
                 << kembali << " catatan absensi.\n";
        }
    } else {
        NodeSiswa *s = cariBST(rootBST, u->absensi.nis);
        if (!s) {
            cout << "Gagal undo: siswa pemilik absensi ini sudah tidak ada.\n";
        } else if (cariAbsensi(s->riwayat, u->absensi.tanggal)) {
            cout << "Gagal undo: absensi pada tanggal itu sudah ada.\n";
        } else {
            tambahNodeAbsensi(s->riwayat, u->absensi);
            cout << "Absensi " << s->data.nama << " tanggal "
                 << u->absensi.tanggal << " dikembalikan.\n";
        }
    }

    hapusNodeUndo(u);
}

// ======================= LAPORAN =======================

void rekapKeseluruhan() {
    cout << "\n=======================================================\n";
    cout << "                 REKAP KESELURUHAN\n";
    cout << "=======================================================\n";

    int totalSiswa = 0;
    Hitung semua;
    for (NodeKelas *k = daftarKelas.head; k; k = k->next) {
        totalSiswa += k->daftarSiswa.jumlah;
        Hitung h = hitungKelas(k);
        semua.hadir += h.hadir; semua.izin += h.izin;
        semua.sakit += h.sakit; semua.alpa += h.alpa;
    }

    if (semua.total() == 0) {
        cout << "Belum ada data absensi.\n";
        return;
    }

    cout << "Total Kelas   : " << daftarKelas.jumlah << endl;
    cout << "Total Siswa   : " << totalSiswa << endl;
    cout << "-------------------------------------------------------\n";
    cetakRingkasan(semua);

    cout << "\nRingkasan per kelas:\n";
    cout << left << setw(14) << "Kelas" << setw(8) << "Siswa" << setw(4) << "H"
         << setw(4) << "I" << setw(4) << "S" << setw(4) << "A" << "% Hadir\n";
    cout << "-------------------------------------------------------\n";
    for (NodeKelas *k = daftarKelas.head; k; k = k->next) {
        Hitung h = hitungKelas(k);
        cout << left << setw(14) << k->data.kode << setw(8) << k->daftarSiswa.jumlah
             << setw(4) << h.hadir << setw(4) << h.izin << setw(4) << h.sakit
             << setw(4) << h.alpa << h.persen() << "%\n";
    }
    cout << "=======================================================\n";
}

void rekapHarian() {
    cout << "\n=== REKAP HARIAN ===\n";
    string tanggal = inputTanggal("Tanggal (DD-MM-YYYY): ");

    Hitung h;
    int totalSiswa = 0, belum = 0;
    for (NodeKelas *k = daftarKelas.head; k; k = k->next) {
        for (NodeSiswa *s = k->daftarSiswa.head; s; s = s->next) {
            totalSiswa++;
            NodeAbsensi *a = cariAbsensi(s->riwayat, tanggal);
            if (a) tambahHitung(h, a->data.status);
            else belum++;
        }
    }

    cout << "\n=======================================================\n";
    cout << "            REKAP ABSENSI " << tanggal << endl;
    cout << "=======================================================\n";
    if (totalSiswa == 0) {
        cout << "Belum ada data siswa.\n";
        return;
    }
    cout << "Total siswa      : " << totalSiswa << endl;
    cout << "Belum diabsen    : " << belum << endl;
    cout << "-------------------------------------------------------\n";
    cetakRingkasan(h);
    cout << "=======================================================\n";
}

void rekapPerKelas() {
    cout << "\n=== REKAP PER KELAS ===\n";
    if (daftarKelas.jumlah == 0) {
        cout << "Belum ada data kelas.\n";
        return;
    }

    tampilKodeKelas();
    string kode = inputKode("Kode kelas: ");
    NodeKelas *k = cariKelas(daftarKelas, kode);

    if (!k) {
        cout << "Kelas tidak ditemukan!\n";
        return;
    }

    cout << "\n=======================================================\n";
    cout << "   REKAP KELAS " << k->data.nama << " (" << k->data.kode << ")\n";
    cout << "=======================================================\n";
    if (k->daftarSiswa.jumlah == 0) {
        cout << "Belum ada siswa di kelas ini.\n";
        return;
    }
    cout << "Jumlah siswa  : " << k->daftarSiswa.jumlah << endl;
    cetakRingkasan(hitungKelas(k));
    cout << "\nRekap per siswa:\n";
    cetakTabelSiswa(k);
    cout << "=======================================================\n";
}
