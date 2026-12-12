// ==================================================
// NAMA FILE : Pesanan.h
// JENIS     : Header (.h) - Modul Pesanan & Status Pelayanan
// ==================================================
#ifndef PESANAN_H
#define PESANAN_H

#include <string>
#include <vector>
#include "Meja.h"

using namespace std;

// Format pesanan.txt:
// id_pesanan|id_pelanggan|tipe_pesanan|nomor_meja|id_menu|jumlah|nama_menu|kategori|harga
struct ItemPesanan {
    int id_menu;
    string nama_menu;
    string kategori; // "Makanan" atau "Minuman"
    int harga;
    int jumlah;
};

struct Pesanan {
    int id_pesanan;          // 0 = pesanan batal / tidak jadi
    int id_pelanggan;
    LayananMeja layanan;
    vector<ItemPesanan> item;
};

// Format status_pesanan.txt:
// id_pesanan|status|waktu_update|diproses_oleh
// status: "Sedang Dilayani" atau "Sudah Dilayani"
struct StatusPesanan {
    int id_pesanan;
    string status;
    string waktu_update;
    string diproses_oleh;
};

int hitungTotal(const Pesanan& p);
void tampilRingkasan(const Pesanan& p);
Pesanan buatPesanan();
bool muatPesanan(int id_pesanan, Pesanan& hasil);
vector<Pesanan> muatSemuaPesanan();

// Manajemen status pesanan (terhubung POV Pelanggan <-> POV Admin)
vector<StatusPesanan> muatStatusPesanan();
void simpanStatusPesanan(const vector<StatusPesanan>& daftar);
string ambilStatusPesanan(int id_pesanan);
void setStatusPesanan(int id_pesanan, const string& statusBaru, const string& oleh);

// Fitur POV Pelanggan & POV Admin
void cekStatusPesananPelanggan();
void tampilDaftarPesananAdmin(const string& filterStatus = "");
void menuKelolaPesananAdmin(const string& namaAdmin);

#endif
