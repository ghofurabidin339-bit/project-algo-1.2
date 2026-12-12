// ==================================================
// NAMA FILE : Pelanggan.cpp
// JENIS     : Implementasi (.cpp) - Modul Data Pelanggan
// ==================================================
#include "Pelanggan.h"
#include "Util.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

vector<DataPelanggan> muatPelanggan() {
    vector<DataPelanggan> daftar;
    ifstream file("pelanggan.txt");
    string baris;

    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.size() < 3) continue;

        DataPelanggan d;
        d.id_pelanggan   = atoi(p[0].c_str());
        d.nama_pelanggan = p[1];
        d.no_wa          = p[2];
        daftar.push_back(d);
    }
    file.close();
    return daftar;
}

void simpanPelanggan(const vector<DataPelanggan>& daftar) {
    ofstream file("pelanggan.txt");
    for (size_t i = 0; i < daftar.size(); i++) {
        file << daftar[i].id_pelanggan << "|" << daftar[i].nama_pelanggan
             << "|" << daftar[i].no_wa << "\n";
    }
    file.close();
}

int cariPelanggan(const vector<DataPelanggan>& daftar, int id) {
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_pelanggan == id) return (int)i;
    }
    return -1;
}

void tampilPelanggan() {
    vector<DataPelanggan> daftar = muatPelanggan();
    cout << "\n========== DAFTAR PELANGGAN ==========\n";
    if (daftar.empty()) {
        cout << "(belum ada pelanggan)\n";
        return;
    }
    cout << left << setw(5) << "ID" << setw(22) << "Nama" << "No. WA\n";
    cout << "----------------------------------------\n";
    for (size_t i = 0; i < daftar.size(); i++) {
        cout << left << setw(5) << daftar[i].id_pelanggan
             << setw(22) << daftar[i].nama_pelanggan
             << daftar[i].no_wa << "\n";
    }
    cout << "----------------------------------------\n";
}

void daftarPelangganBaru() {
    vector<DataPelanggan> daftar = muatPelanggan();

    DataPelanggan d;
    d.id_pelanggan = 1;
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_pelanggan >= d.id_pelanggan) d.id_pelanggan = daftar[i].id_pelanggan + 1;
    }

    d.nama_pelanggan = bacaString("Nama pelanggan : ");
    d.no_wa          = bacaString("No. WA         : ");

    daftar.push_back(d);
    simpanPelanggan(daftar);
    cout << "Pelanggan berhasil didaftarkan (ID " << d.id_pelanggan << ").\n";
}
