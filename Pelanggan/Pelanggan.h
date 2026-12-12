// ==================================================
// NAMA FILE : Pelanggan.h
// JENIS     : Header (.h) - Modul Data Pelanggan
// ==================================================
#ifndef PELANGGAN_H
#define PELANGGAN_H

#include <string>
#include <vector>

using namespace std;

// Format pelanggan.txt: id|nama|no_wa
struct DataPelanggan {
    int id_pelanggan;
    string nama_pelanggan;
    string no_wa;
};

vector<DataPelanggan> muatPelanggan();
void simpanPelanggan(const vector<DataPelanggan>& daftar);
int cariPelanggan(const vector<DataPelanggan>& daftar, int id);
void tampilPelanggan();
void daftarPelangganBaru();

#endif
