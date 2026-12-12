// ==================================================
// NAMA FILE : Transaksi.h
// JENIS     : Header (.h) - Modul Transaksi, Pendapatan & Manajemen Penjualan Otomatis
// ==================================================
#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include <string>
#include <vector>
#include "Pesanan.h"

using namespace std;

// Format transaksi.txt:
// id_transaksi|id_pesanan|total|bayar|kembali|metode|tanggal
struct DataTransaksi {
    int id_transaksi;
    int id_pesanan;
    int total;
    int bayar;
    int kembali;
    string metode;
    string tanggal;
};

// Format pendapatan.txt:
// id_pendapatan|tanggal|sumber|keterangan|nominal
// sumber: "Penjualan" (otomatis dari transaksi) atau "Manual" (dicatat admin)
struct DataPendapatan {
    int id_pendapatan;
    string tanggal;
    string sumber;
    string keterangan;
    int nominal;
};

vector<DataTransaksi> muatTransaksi();
bool cariTransaksiByPesanan(int id_pesanan, DataTransaksi& hasil);
void prosesPembayaran(const Pesanan& p);
void tampilRiwayat();
void perbaruiLaporanPenjualanOtomatis();
void manajemenDataPenjualanOtomatis();

// Fitur Catat & Lihat Pendapatan (POV Admin)
vector<DataPendapatan> muatPendapatan();
void catatPendapatanOtomatis(const DataTransaksi& t);
void catatPendapatanManual(const string& namaAdmin);
void tampilPendapatan();
void menuPendapatanAdmin(const string& namaAdmin);

#endif
