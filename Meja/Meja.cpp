// ==================================================
// NAMA FILE : Meja.cpp
// JENIS     : Implementasi (.cpp) - Modul Makan di Sini / Bawa Pulang
// ==================================================
#include "Meja.h"
#include "Util.h"

#include <iostream>

using namespace std;

LayananMeja pilihLayananMeja() {
    LayananMeja l;
    cout << "\nPilih Tipe Pesanan:\n";
    cout << "1. Makan di Sini (Dine-In)\n";
    cout << "2. Bawa Pulang (Takeaway)\n";
    int pil = bacaInt("Pilihan (1-2): ", 1, 2);

    if (pil == 1) {
        l.tipe_pesanan = "Makan di Sini";
        l.nomor_meja   = bacaInt("Pilih Nomor Meja (1 - 20): ", 1, 20);
        cout << "Layanan diset: " << formatLayananMeja(l) << "\n";
    } else {
        l.tipe_pesanan = "Bawa Pulang";
        l.nomor_meja   = 0;
        cout << "Layanan diset: " << formatLayananMeja(l) << "\n";
    }
    return l;
}

string formatLayananMeja(const LayananMeja& l) {
    if (l.tipe_pesanan == "Makan di Sini" && l.nomor_meja > 0) {
        return "Makan di Sini (Meja No. " + intKeStr(l.nomor_meja) + ")";
    }
    return "Bawa Pulang";
}
