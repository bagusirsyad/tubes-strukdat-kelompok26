// ============================================================
// utils.cpp  (PROGRES 2)
// Validasi input, validasi tanggal, dan tampilan menu
// ============================================================
#include "utils.h"
#include "fitur.h"
#include "kelas.h"
#include "data.h"
#include <iostream>
#include <cstdlib>
using namespace std;

// ======================= VALIDASI =======================

string trim(const string &s) {
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r\n");
    return s.substr(awal, akhir - awal + 1);
}

static bool semuaAngka(const string &s) {
    if (s.empty()) return false;
    for (char c : s)
        if (c < '0' || c > '9') return false;
    return true;
}

static string bacaBaris() {
    string baris;
    if (!getline(cin, baris)) {          // input habis (Ctrl+D / Ctrl+Z)
        cout << "\nInput berakhir. Menyimpan data...\n";
        simpanData();
        bersihkanSemua();
        exit(0);
    }
    return baris;
}

bool validTanggal(const string &tgl) {
    if (tgl.size() != 10 || tgl[2] != '-' || tgl[5] != '-') return false;
    string d = tgl.substr(0, 2), m = tgl.substr(3, 2), y = tgl.substr(6, 4);
    if (!semuaAngka(d) || !semuaAngka(m) || !semuaAngka(y)) return false;

    int hari = stoi(d), bulan = stoi(m), tahun = stoi(y);
    if (tahun < 1900 || tahun > 2100) return false;
    if (bulan < 1 || bulan > 12) return false;

    int hariPerBulan[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool kabisat = (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
    if (kabisat) hariPerBulan[1] = 29;

    return hari >= 1 && hari <= hariPerBulan[bulan - 1];
}

int inputAngka(const string &prompt, int minimal, int maksimal) {
    while (true) {
        cout << prompt;
        string s = trim(bacaBaris());
        if (semuaAngka(s) && s.size() <= 6) {
            int n = stoi(s);
            if (n >= minimal && n <= maksimal) return n;
        }
        cout << "Input tidak valid! Masukkan angka " << minimal
             << " sampai " << maksimal << ".\n";
    }
}

string inputTeks(const string &prompt) {
    while (true) {
        cout << prompt;
        string s = trim(bacaBaris());
        if (s.empty()) {
            cout << "Input tidak boleh kosong!\n";
        } else if (s.find('|') != string::npos) {
            cout << "Karakter '|' tidak boleh dipakai!\n";   // dipakai sebagai pemisah file
        } else {
            return s;
        }
    }
}

string inputKode(const string &prompt) {
    while (true) {
        string s = inputTeks(prompt);
        if (s.find(' ') == string::npos) return s;
        cout << "Tidak boleh mengandung spasi!\n";
    }
}

string inputTanggal(const string &prompt) {
    while (true) {
        string s = inputTeks(prompt);
        if (validTanggal(s)) return s;
        cout << "Tanggal tidak valid! Gunakan format DD-MM-YYYY (contoh 17-08-2025).\n";
    }
}

bool inputYaTidak(const string &prompt) {
    while (true) {
        cout << prompt;
        string s = trim(bacaBaris());
        if (s == "y" || s == "Y") return true;
        if (s == "n" || s == "N") return false;
        cout << "Ketik y atau n.\n";
    }
}

// ======================= TAMPILAN MENU =======================

void menuKelas() {
    int pilihan;
    do {
        cout << "\n=================================\n";
        cout << "          KELOLA KELAS\n";
        cout << "=================================\n";
        cout << "1. Tambah Kelas\n";
        cout << "2. Lihat Daftar Kelas\n";
        cout << "3. Edit Kelas\n";
        cout << "4. Hapus Kelas\n";
        cout << "5. Lihat Siswa per Kelas\n";
        cout << "6. Kembali\n";
        cout << "=================================\n";
        pilihan = inputAngka("Pilih menu: ", 1, 6);

        switch (pilihan) {
            case 1: tambahKelas();       break;
            case 2: lihatKelas();        break;
            case 3: editKelas();         break;
            case 4: hapusKelas();        break;
            case 5: lihatSiswaPerKelas(); break;
            case 6: cout << "Kembali ke menu utama.\n"; break;
        }
    } while (pilihan != 6);
}

void menuSiswa() {
    int pilihan;
    do {
        cout << "\n=================================\n";
        cout << "          KELOLA SISWA\n";
        cout << "=================================\n";
        cout << "1. Tambah Siswa\n";
        cout << "2. Lihat Daftar Siswa\n";
        cout << "3. Edit Siswa\n";
        cout << "4. Hapus Siswa\n";
        cout << "5. Kembali\n";
        cout << "=================================\n";
        pilihan = inputAngka("Pilih menu: ", 1, 5);

        switch (pilihan) {
            case 1: tambahSiswa(); break;
            case 2: lihatSiswa();  break;
            case 3: editSiswa();   break;
            case 4: hapusSiswa();  break;
            case 5: cout << "Kembali ke menu utama.\n"; break;
        }
    } while (pilihan != 5);
}

void menuAbsensi() {
    int pilihan;
    do {
        cout << "\n=================================\n";
        cout << "            ABSENSI\n";
        cout << "=================================\n";
        cout << "1. Catat Absensi\n";
        cout << "2. Lihat Absensi Siswa\n";
        cout << "3. Edit Absensi\n";
        cout << "4. Hapus Absensi\n";
        cout << "5. Kembali\n";
        cout << "=================================\n";
        pilihan = inputAngka("Pilih menu: ", 1, 5);

        switch (pilihan) {
            case 1: catatAbsensi(); break;
            case 2: lihatAbsensi(); break;
            case 3: editAbsensi();  break;
            case 4: hapusAbsensi(); break;
            case 5: cout << "Kembali ke menu utama.\n"; break;
        }
    } while (pilihan != 5);
}

void menuPencarian() {
    int pilihan;
    do {
        cout << "\n=================================\n";
        cout << "        PENCARIAN SISWA\n";
        cout << "=================================\n";
        cout << "1. Cari berdasarkan NIS (BST)\n";
        cout << "2. Cari berdasarkan Nama\n";
        cout << "3. Daftar Siswa Terurut NIS (BST)\n";
        cout << "4. Kembali\n";
        cout << "=================================\n";
        pilihan = inputAngka("Pilih menu: ", 1, 4);

        switch (pilihan) {
            case 1: cariSiswaNIS();    break;
            case 2: cariSiswaNama();   break;
            case 3: lihatSiswaTerurut(); break;
            case 4: cout << "Kembali ke menu utama.\n"; break;
        }
    } while (pilihan != 4);
}

void menuRiwayat() {
    int pilihan;
    do {
        cout << "\n=================================\n";
        cout << "        RIWAYAT ABSENSI\n";
        cout << "=================================\n";
        cout << "1. Berdasarkan Siswa\n";
        cout << "2. Berdasarkan Kelas\n";
        cout << "3. Berdasarkan Tanggal\n";
        cout << "4. Kembali\n";
        cout << "=================================\n";
        pilihan = inputAngka("Pilih menu: ", 1, 4);

        switch (pilihan) {
            case 1: riwayatSiswa();   break;
            case 2: riwayatKelas();   break;
            case 3: riwayatTanggal(); break;
            case 4: cout << "Kembali ke menu utama.\n"; break;
        }
    } while (pilihan != 4);
}

void menuLaporan() {
    int pilihan;
    do {
        cout << "\n=================================\n";
        cout << "            LAPORAN\n";
        cout << "=================================\n";
        cout << "1. Rekap Keseluruhan\n";
        cout << "2. Rekap Harian\n";
        cout << "3. Rekap per Kelas\n";
        cout << "4. Kembali\n";
        cout << "=================================\n";
        pilihan = inputAngka("Pilih menu: ", 1, 4);

        switch (pilihan) {
            case 1: rekapKeseluruhan(); break;
            case 2: rekapHarian();      break;
            case 3: rekapPerKelas();    break;
            case 4: cout << "Kembali ke menu utama.\n"; break;
        }
    } while (pilihan != 4);
}

void menuUtama() {
    if (!muatData()) cout << "Belum ada file data, mulai dengan data kosong.\n";

    int pilihan;
    do {
        cout << "\n========================================\n";
        cout << "        APLIKASI ABSENSI SISWA\n";
        cout << "========================================\n";
        cout << "1. Kelola Kelas\n";
        cout << "2. Kelola Siswa\n";
        cout << "3. Absensi\n";
        cout << "4. Pencarian Siswa\n";
        cout << "5. Riwayat Absensi\n";
        cout << "6. Laporan\n";
        cout << "7. Undo Hapus Terakhir (" << stackUndo.jumlah << " tersimpan)\n";
        cout << "8. Simpan Data\n";
        cout << "9. Keluar\n";
        cout << "========================================\n";
        pilihan = inputAngka("Pilih menu: ", 1, 9);

        switch (pilihan) {
            case 1: menuKelas();     break;
            case 2: menuSiswa();     break;
            case 3: menuAbsensi();   break;
            case 4: menuPencarian(); break;
            case 5: menuRiwayat();   break;
            case 6: menuLaporan();   break;
            case 7: undoHapus();     break;
            case 8:
                cout << (simpanData() ? "Data berhasil disimpan.\n" : "Gagal menyimpan data!\n");
                break;
            case 9:
                cout << (simpanData() ? "\nData tersimpan. " : "\nGagal menyimpan data! ")
                     << "Program selesai. Terima kasih!\n";
                break;
        }
    } while (pilihan != 9);

    bersihkanSemua();
}
