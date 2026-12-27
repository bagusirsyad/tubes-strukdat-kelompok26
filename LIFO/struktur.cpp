// ============================================================
// struktur.cpp  (PROGRES 2)
// Implementasi multi linked list (Kelas -> Siswa -> Absensi) dan Stack
// ============================================================
#include "struktur.h"

ListKelas daftarKelas;
Stack stackUndo;

// ======================= DLL KELAS =======================

void tambahNodeKelas(ListKelas &l, const Kelas &k) {
    NodeKelas *baru = new NodeKelas;
    baru->data = k;
    baru->prev = l.tail;
    if (l.tail) l.tail->next = baru;
    else l.head = baru;
    l.tail = baru;
    l.jumlah++;
}

NodeKelas *cariKelas(const ListKelas &l, const string &kode) {
    for (NodeKelas *p = l.head; p; p = p->next)
        if (p->data.kode == kode) return p;
    return nullptr;
}

void hapusNodeKelas(ListKelas &l, NodeKelas *n) {
    if (!n) return;
    if (n->prev) n->prev->next = n->next;
    else l.head = n->next;
    if (n->next) n->next->prev = n->prev;
    else l.tail = n->prev;
    kosongkanSiswa(n->daftarSiswa);   // bebaskan anak-anaknya
    delete n;
    l.jumlah--;
}

void kosongkanKelas(ListKelas &l) {
    while (l.head) hapusNodeKelas(l, l.head);
}

// ======================= DLL SISWA =======================

NodeSiswa *tambahNodeSiswa(ListSiswa &l, const Siswa &s) {
    NodeSiswa *baru = new NodeSiswa;
    baru->data = s;
    sambungNodeSiswa(l, baru);
    return baru;
}

void lepasNodeSiswa(ListSiswa &l, NodeSiswa *n) {
    if (!n) return;
    if (n->prev) n->prev->next = n->next;
    else l.head = n->next;
    if (n->next) n->next->prev = n->prev;
    else l.tail = n->prev;
    n->next = n->prev = nullptr;
    l.jumlah--;
}

void sambungNodeSiswa(ListSiswa &l, NodeSiswa *n) {
    n->next = nullptr;
    n->prev = l.tail;
    if (l.tail) l.tail->next = n;
    else l.head = n;
    l.tail = n;
    l.jumlah++;
}

void hapusNodeSiswa(ListSiswa &l, NodeSiswa *n) {
    if (!n) return;
    lepasNodeSiswa(l, n);
    kosongkanAbsensi(n->riwayat);
    delete n;
}

void kosongkanSiswa(ListSiswa &l) {
    while (l.head) hapusNodeSiswa(l, l.head);
}

// ======================= DLL ABSENSI =======================

void tambahNodeAbsensi(ListAbsensi &l, const Absensi &a) {
    NodeAbsensi *baru = new NodeAbsensi;
    baru->data = a;
    baru->prev = l.tail;
    if (l.tail) l.tail->next = baru;
    else l.head = baru;
    l.tail = baru;
    l.jumlah++;
}

NodeAbsensi *cariAbsensi(const ListAbsensi &l, const string &tanggal,
                         const NodeAbsensi *kecuali) {
    for (NodeAbsensi *p = l.head; p; p = p->next) {
        if (p == kecuali) continue;
        if (p->data.tanggal == tanggal) return p;
    }
    return nullptr;
}

NodeAbsensi *ambilNodeKe(const ListAbsensi &l, int nomor) {
    if (nomor < 1 || nomor > l.jumlah) return nullptr;
    NodeAbsensi *p = l.head;
    for (int i = 1; i < nomor; i++) p = p->next;
    return p;
}

void hapusNodeAbsensi(ListAbsensi &l, NodeAbsensi *n) {
    if (!n) return;
    if (n->prev) n->prev->next = n->next;
    else l.head = n->next;
    if (n->next) n->next->prev = n->prev;
    else l.tail = n->prev;
    delete n;
    l.jumlah--;
}

void kosongkanAbsensi(ListAbsensi &l) {
    while (l.head) hapusNodeAbsensi(l, l.head);
}

// ======================= STACK UNDO =======================

bool stackKosong(const Stack &s) {
    return s.top == nullptr;
}

void pushUndo(Stack &s, NodeUndo *n) {
    n->next = s.top;
    s.top = n;
    s.jumlah++;
}

NodeUndo *popUndo(Stack &s) {
    if (!s.top) return nullptr;
    NodeUndo *n = s.top;
    s.top = n->next;
    n->next = nullptr;
    s.jumlah--;
    return n;
}

void hapusNodeUndo(NodeUndo *n) {
    if (!n) return;
    kosongkanAbsensi(n->absensiTerkait);
    delete n;
}

void kosongkanStack(Stack &s) {
    while (!stackKosong(s)) hapusNodeUndo(popUndo(s));
}
