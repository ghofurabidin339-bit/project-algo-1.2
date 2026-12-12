// ==================================================
// NAMA FILE : Struk.h
// JENIS     : Header (.h) - Modul Cetak Struk, Catatan Harian & Struk Makanan/Minuman
// ==================================================
#ifndef STRUK_H
#define STRUK_H

#include <string>
#include "Transaksi.h"

using namespace std;

struct DataStruk {
    DataTransaksi transaksi;
    Pesanan pesanan;
    string nama_pelanggan;
    string no_wa;
};

void bukaBrowser(const string& namaFile);
void cetakStrukKonsol(const DataTransaksi& t);
void cetakStrukWeb(const DataTransaksi& t);
void cetakUlangStrukWeb();
void cetakCatatanBelanjaHarian();
void cetakStrukMakananMinuman();
void menuStrukAdmin();

#endif
