// ============================================================
// kelas.cpp  (PROGRES 2)
// CRUD kelas + riwayat absensi per siswa, kelas, dan tanggal
// ============================================================
#include "kelas.h"
#include "fitur.h"
#include "struktur.h"
#include "data.h"
#include "utils.h"
#include <iostream>
#include <iomanip>
using namespace std;

// ======================= KELAS =======================

void tampilKodeKelas() {
    cout << "Kelas tersedia: ";
    for (NodeKelas *k = daftarKelas.head; k; k = k->next) {
        cout << k->data.kode;
        if (k->next) cout << ", ";
    }
    cout << endl;
}

void tambahKelas() {
    cout << "\n=== TAMBAH KELAS ===\n";
    Kelas k;
    k.kode = inputKode("Kode kelas (tanpa spasi, contoh X-IPA-1) : ");

    if (cariKelas(daftarKelas, k.kode)) {
        cout << "Kode kelas sudah terdaftar! Data tidak ditambahkan.\n";
        return;
    }

    k.nama = inputTeks("Nama kelas : ");
    tambahNodeKelas(daftarKelas, k);
    cout << "\nKelas berhasil ditambahkan!\n";
}

void lihatKelas() {
    cout << "\n=== DAFTAR KELAS ===\n";
    if (daftarKelas.jumlah == 0) {
        cout << "Belum ada data kelas.\n";
        return;
    }

    int no = 1;
    for (NodeKelas *k = daftarKelas.head; k; k = k->next) {
        cout << no++ << ". " << left << setw(12) << k->data.kode
             << setw(22) << k->data.nama
             << k->daftarSiswa.jumlah << " siswa\n";
    }
}

void editKelas() {
    cout << "\n=== EDIT KELAS ===\n";
    if (daftarKelas.jumlah == 0) {
        cout << "Belum ada data kelas.\n";
        return;
    }

    tampilKodeKelas();
    string kode = inputKode("Kode kelas yang ingin diedit: ");
    NodeKelas *k = cariKelas(daftarKelas, kode);

    if (!k) {
        cout << "Kelas tidak ditemukan!\n";
        return;
    }

    cout << "Nama lama : " << k->data.nama << " (kode tidak dapat diubah)\n";
    k->data.nama = inputTeks("Nama baru : ");
    cout << "\nData kelas berhasil diedit!\n";
}

void hapusKelas() {
    cout << "\n=== HAPUS KELAS ===\n";
    if (daftarKelas.jumlah == 0) {
        cout << "Belum ada data kelas.\n";
        return;
    }

    tampilKodeKelas();
    string kode = inputKode("Kode kelas yang ingin dihapus: ");
    NodeKelas *k = cariKelas(daftarKelas, kode);

    if (!k) {
        cout << "Kelas tidak ditemukan!\n";
        return;
    }

    if (k->daftarSiswa.jumlah > 0) {
        cout << "Kelas masih memiliki " << k->daftarSiswa.jumlah
             << " siswa! Pindahkan atau hapus siswanya dulu.\n";
        return;
    }

    if (!inputYaTidak("Hapus kelas " + k->data.nama + "? (y/n): ")) {
        cout << "Penghapusan dibatalkan.\n";
        return;
    }

    hapusNodeKelas(daftarKelas, k);
    cout << "\nKelas berhasil dihapus!\n";
}

void lihatSiswaPerKelas() {
    cout << "\n=== SISWA PER KELAS ===\n";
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

    cout << "\nKelas " << k->data.nama << " (" << k->data.kode << ")\n";
    if (k->daftarSiswa.jumlah == 0) {
        cout << "Belum ada siswa di kelas ini.\n";
        return;
    }

    int no = 1;
    for (NodeSiswa *s = k->daftarSiswa.head; s; s = s->next) {
        cout << no++ << ". " << left << setw(12) << s->data.nis
             << setw(20) << s->data.nama << s->data.jenisKelamin << endl;
    }
    cout << "Total: " << k->daftarSiswa.jumlah << " siswa\n";
}

// ======================= RIWAYAT ABSENSI =======================

void riwayatSiswa() {
    cout << "\n=== RIWAYAT ABSENSI SISWA ===\n";
    string nis = inputKode("Masukkan NIS: ");
    NodeSiswa *s = cariBST(rootBST, nis);

    if (!s) {
        cout << "Siswa tidak ditemukan!\n";
        return;
    }

    cout << "Nama  : " << s->data.nama << endl;
    cout << "Kelas : " << s->data.kelas << endl;
    tampilRiwayatSiswa(s);
}

void riwayatKelas() {
    cout << "\n=== RIWAYAT ABSENSI KELAS ===\n";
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

    cout << "\nKelas " << k->data.nama << " (" << k->data.kode << ")\n";
    if (k->daftarSiswa.jumlah == 0) {
        cout << "Belum ada siswa di kelas ini.\n";
        return;
    }

    // kelas -> siswa -> riwayat absensi
    for (NodeSiswa *s = k->daftarSiswa.head; s; s = s->next) {
        cout << "\n" << s->data.nis << " - " << s->data.nama << endl;
        if (s->riwayat.jumlah == 0) {
            cout << "   Belum ada absensi.\n";
            continue;
        }
        for (NodeAbsensi *a = s->riwayat.head; a; a = a->next)
            cout << "   " << a->data.tanggal << "  " << a->data.status << endl;
    }
}

void riwayatTanggal() {
    cout << "\n=== RIWAYAT ABSENSI PER TANGGAL ===\n";
    string tanggal = inputTanggal("Tanggal (DD-MM-YYYY): ");

    int ditemukan = 0;
    for (NodeKelas *k = daftarKelas.head; k; k = k->next) {
        for (NodeSiswa *s = k->daftarSiswa.head; s; s = s->next) {
            NodeAbsensi *a = cariAbsensi(s->riwayat, tanggal);
            if (!a) continue;
            if (ditemukan == 0) {
                cout << left << setw(12) << "NIS" << setw(20) << "Nama"
                     << setw(12) << "Kelas" << "Status\n";
                cout << "------------------------------------------------------\n";
            }
            cout << left << setw(12) << s->data.nis << setw(20) << s->data.nama
                 << setw(12) << k->data.kode << a->data.status << endl;
            ditemukan++;
        }
    }

    if (ditemukan == 0) cout << "Tidak ada absensi pada tanggal " << tanggal << ".\n";
    else cout << "\nTotal: " << ditemukan << " catatan absensi.\n";
}
