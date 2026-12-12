// ==================================================
// NAMA FILE : Transaksi.cpp
// JENIS     : Implementasi (.cpp) - Modul Transaksi, Pendapatan & Manajemen Penjualan Otomatis
// ==================================================
#include "Transaksi.h"
#include "Pelanggan.h"
#include "Struk.h"
#include "Util.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <algorithm>

using namespace std;

struct RekapMenuJual {
    string nama_menu;
    string kategori;
    int qty_terjual;
    int omzet;
};

static bool bandingRekapMenu(const RekapMenuJual& a, const RekapMenuJual& b) {
    if (a.qty_terjual != b.qty_terjual) return a.qty_terjual > b.qty_terjual;
    return a.omzet > b.omzet;
}

vector<DataTransaksi> muatTransaksi() {
    vector<DataTransaksi> daftar;
    ifstream file("transaksi.txt");
    string baris;

    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.size() < 7) continue;

        DataTransaksi t;
        t.id_transaksi = atoi(p[0].c_str());
        t.id_pesanan   = atoi(p[1].c_str());
        t.total        = atoi(p[2].c_str());
        t.bayar        = atoi(p[3].c_str());
        t.kembali      = atoi(p[4].c_str());
        t.metode       = p[5];
        t.tanggal      = p[6];
        daftar.push_back(t);
    }
    return daftar;
}

bool cariTransaksiByPesanan(int id_pesanan, DataTransaksi& hasil) {
    vector<DataTransaksi> daftar = muatTransaksi();
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_pesanan == id_pesanan) {
            hasil = daftar[i];
            return true;
        }
    }
    return false;
}

vector<DataPendapatan> muatPendapatan() {
    vector<DataPendapatan> daftar;
    ifstream file("pendapatan.txt");
    string baris;

    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.size() < 5) continue;

        DataPendapatan d;
        d.id_pendapatan = atoi(p[0].c_str());
        d.tanggal       = p[1];
        d.sumber        = p[2];
        d.keterangan    = p[3];
        d.nominal       = atoi(p[4].c_str());
        daftar.push_back(d);
    }
    file.close();
    return daftar;
}

static int idPendapatanBaru() {
    vector<DataPendapatan> daftar = muatPendapatan();
    int terbesar = 0;
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_pendapatan > terbesar) terbesar = daftar[i].id_pendapatan;
    }
    return terbesar + 1;
}

void catatPendapatanOtomatis(const DataTransaksi& t) {
    int idBaru = idPendapatanBaru();
    ofstream file("pendapatan.txt", ios::app);
    file << idBaru << "|"
         << t.tanggal << "|"
         << "Penjualan|"
         << "Transaksi #STRUK-" << t.id_transaksi << " (Pesanan #" << t.id_pesanan << " - " << t.metode << ")|"
         << t.total << "\n";
    file.close();
}

void catatPendapatanManual(const string& namaAdmin) {
    cout << "\n========= CATAT PENDAPATAN BARU (ADMIN) =========\n";
    string ket     = bacaString("Keterangan pendapatan (mis. Katering / Pesanan WA): ");
    int nominal    = bacaInt("Nominal pendapatan (Rp) : ", 100, 1000000000);
    string tanggal = tanggalSekarang();
    int idBaru     = idPendapatanBaru();

    ofstream file("pendapatan.txt", ios::app);
    file << idBaru << "|"
         << tanggal << "|"
         << "Manual|"
         << ket << " (oleh " << namaAdmin << ")|"
         << nominal << "\n";
    file.close();

    cout << "Pendapatan sebesar " << rupiah(nominal)
         << " berhasil dicatat (ID #" << idBaru << ").\n";
}

void tampilPendapatan() {
    vector<DataPendapatan> daftar = muatPendapatan();
    string hariIni = tanggalHariIni();

    int totalPenjualan = 0, totalManual = 0, totalHariIni = 0;

    cout << "\n===============================================================================\n";
    cout << "                    CATATAN & REKAP PENDAPATAN - THE BONE\n";
    cout << "===============================================================================\n";
    if (daftar.empty()) {
        cout << "(Belum ada catatan pendapatan)\n";
        cout << "===============================================================================\n";
        return;
    }

    cout << left << setw(5) << "ID" << setw(18) << "Tanggal"
         << setw(11) << "Sumber" << setw(31) << "Keterangan" << "Nominal\n";
    cout << "-------------------------------------------------------------------------------\n";

    for (size_t i = 0; i < daftar.size(); i++) {
        const DataPendapatan& d = daftar[i];
        cout << left << setw(5) << d.id_pendapatan
             << setw(18) << d.tanggal
             << setw(11) << d.sumber
             << setw(31) << d.keterangan.substr(0, 30)
             << rupiah(d.nominal) << "\n";

        if (d.sumber == "Penjualan") totalPenjualan += d.nominal;
        else totalManual += d.nominal;

        if (d.tanggal.size() >= 10 && d.tanggal.substr(0, 10) == hariIni) {
            totalHariIni += d.nominal;
        }
    }

    cout << "-------------------------------------------------------------------------------\n";
    cout << "Pendapatan Penjualan (Otomatis) : " << rupiah(totalPenjualan) << "\n";
    cout << "Pendapatan Tambahan (Manual)    : " << rupiah(totalManual) << "\n";
    cout << "Pendapatan Hari Ini (" << hariIni << "): " << rupiah(totalHariIni) << "\n";
    cout << "TOTAL PENDAPATAN KESELURUHAN    : " << rupiah(totalPenjualan + totalManual) << "\n";
    cout << "===============================================================================\n";
}

void menuPendapatanAdmin(const string& namaAdmin) {
    int pil;
    do {
        cout << "\n=========== CATAT & LIHAT PENDAPATAN ===========\n";
        cout << "1. Lihat Catatan & Rekap Pendapatan\n";
        cout << "2. Catat Pendapatan Baru (Manual / Tambahan)\n";
        cout << "0. Kembali ke Menu Admin\n";
        pil = bacaInt("Pilih menu: ", 0, 2);

        switch (pil) {
            case 1: tampilPendapatan(); break;
            case 2: catatPendapatanManual(namaAdmin); break;
            case 0: break;
        }
    } while (pil != 0);
}

void prosesPembayaran(const Pesanan& p) {
    DataTransaksi t;
    t.id_pesanan = p.id_pesanan;
    t.total      = hitungTotal(p);

    vector<DataTransaksi> daftar = muatTransaksi();
    t.id_transaksi = 1;
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_transaksi >= t.id_transaksi) {
            t.id_transaksi = daftar[i].id_transaksi + 1;
        }
    }

    cout << "\n=========== PEMBAYARAN ===========\n";
    cout << "Layanan                  : " << formatLayananMeja(p.layanan) << "\n";
    cout << "Total yang harus dibayar : " << rupiah(t.total) << "\n";
    cout << "Metode: 1. Tunai  2. Transfer  3. QRIS\n";
    int m = bacaInt("Pilih metode: ", 1, 3);
    t.metode = (m == 1) ? "Tunai" : (m == 2) ? "Transfer" : "QRIS";

    do {
        t.bayar = bacaInt("Jumlah bayar: ", 0, 1000000000);
        if (t.bayar < t.total) {
            cout << "Uang kurang, minimal " << rupiah(t.total) << ".\n";
        }
    } while (t.bayar < t.total);

    t.kembali = t.bayar - t.total;
    t.tanggal = tanggalSekarang();

    ofstream file("transaksi.txt", ios::app);
    file << t.id_transaksi << "|" << t.id_pesanan << "|" << t.total << "|"
         << t.bayar << "|" << t.kembali << "|" << t.metode << "|"
         << t.tanggal << "\n";
    file.close();

    // Otomatis catat ke buku pendapatan & perbarui laporan penjualan otomatis
    catatPendapatanOtomatis(t);
    perbaruiLaporanPenjualanOtomatis();

    cout << "Pembayaran berhasil. Kembalian: " << rupiah(t.kembali) << "\n";

    // Cetak struk web otomatis
    cetakStrukWeb(t);
}

void tampilRiwayat() {
    vector<DataTransaksi> daftar = muatTransaksi();
    cout << "\n=============== RIWAYAT TRANSAKSI ===============\n";
    if (daftar.empty()) {
        cout << "(belum ada transaksi)\n";
        return;
    }
    cout << left << setw(6) << "ID" << setw(10) << "Pesanan" << setw(14) << "Total"
         << setw(10) << "Metode" << "Tanggal\n";
    cout << "-----------------------------------------------------\n";
    for (size_t i = 0; i < daftar.size(); i++) {
        cout << left << setw(6) << daftar[i].id_transaksi
             << setw(10) << daftar[i].id_pesanan
             << setw(14) << rupiah(daftar[i].total)
             << setw(10) << daftar[i].metode
             << daftar[i].tanggal << "\n";
    }
    cout << "-----------------------------------------------------\n";
}

static void hitungStatistikPenjualan(
    int& totalTransaksi, int& totalOmzet,
    int& trxHariIni, int& omzetHariIni,
    int& omzetTunai, int& omzetTransfer, int& omzetQris,
    int& qtyMakanan, int& omzetMakanan,
    int& qtyMinuman, int& omzetMinuman,
    vector<RekapMenuJual>& rekapMenu
) {
    totalTransaksi = totalOmzet = 0;
    trxHariIni = omzetHariIni = 0;
    omzetTunai = omzetTransfer = omzetQris = 0;
    qtyMakanan = omzetMakanan = qtyMinuman = omzetMinuman = 0;
    rekapMenu.clear();

    vector<DataTransaksi> daftar = muatTransaksi();
    string hariIni = tanggalHariIni();

    for (size_t i = 0; i < daftar.size(); i++) {
        const DataTransaksi& t = daftar[i];
        totalTransaksi++;
        totalOmzet += t.total;

        if (t.tanggal.size() >= 10 && t.tanggal.substr(0, 10) == hariIni) {
            trxHariIni++;
            omzetHariIni += t.total;
        }

        if (t.metode == "Tunai")         omzetTunai    += t.total;
        else if (t.metode == "Transfer") omzetTransfer += t.total;
        else                             omzetQris     += t.total;

        Pesanan p;
        if (muatPesanan(t.id_pesanan, p)) {
            for (size_t j = 0; j < p.item.size(); j++) {
                const ItemPesanan& it = p.item[j];
                int sub = it.harga * it.jumlah;
                if (it.kategori == "Minuman") {
                    qtyMinuman   += it.jumlah;
                    omzetMinuman += sub;
                } else {
                    qtyMakanan   += it.jumlah;
                    omzetMakanan += sub;
                }

                int pos = -1;
                for (size_t k = 0; k < rekapMenu.size(); k++) {
                    if (rekapMenu[k].nama_menu == it.nama_menu &&
                        rekapMenu[k].kategori == it.kategori) {
                        pos = (int)k;
                        break;
                    }
                }
                if (pos >= 0) {
                    rekapMenu[pos].qty_terjual += it.jumlah;
                    rekapMenu[pos].omzet       += sub;
                } else {
                    RekapMenuJual r;
                    r.nama_menu   = it.nama_menu;
                    r.kategori    = it.kategori;
                    r.qty_terjual = it.jumlah;
                    r.omzet       = sub;
                    rekapMenu.push_back(r);
                }
            }
        }
    }

    sort(rekapMenu.begin(), rekapMenu.end(), bandingRekapMenu);
}

void perbaruiLaporanPenjualanOtomatis() {
    int totalTransaksi, totalOmzet;
    int trxHariIni, omzetHariIni;
    int omzetTunai, omzetTransfer, omzetQris;
    int qtyMakanan, omzetMakanan, qtyMinuman, omzetMinuman;
    vector<RekapMenuJual> rekapMenu;

    hitungStatistikPenjualan(
        totalTransaksi, totalOmzet,
        trxHariIni, omzetHariIni,
        omzetTunai, omzetTransfer, omzetQris,
        qtyMakanan, omzetMakanan, qtyMinuman, omzetMinuman,
        rekapMenu
    );

    ofstream out("laporan_penjualan.txt");
    out << "======================================================\n";
    out << "      LAPORAN MANAJEMEN PENJUALAN OTOMATIS - THE BONE\n";
    out << "======================================================\n";
    out << "Terakhir Diperbarui : " << tanggalSekarang() << "\n";
    out << "Tanggal Hari Ini    : " << tanggalHariIni() << "\n";
    out << "------------------------------------------------------\n";
    out << "Total Transaksi     : " << totalTransaksi << " transaksi\n";
    out << "Total Omzet         : " << rupiah(totalOmzet) << "\n";
    out << "------------------------------------------------------\n";
    out << "Transaksi Hari Ini  : " << trxHariIni << " transaksi\n";
    out << "Omzet Hari Ini      : " << rupiah(omzetHariIni) << "\n";
    out << "------------------------------------------------------\n";
    out << "Metode Pembayaran:\n";
    out << "  - Tunai           : " << rupiah(omzetTunai) << "\n";
    out << "  - Transfer        : " << rupiah(omzetTransfer) << "\n";
    out << "  - QRIS            : " << rupiah(omzetQris) << "\n";
    out << "------------------------------------------------------\n";
    out << "Penjualan per Kategori:\n";
    out << "  - Makanan         : " << qtyMakanan << " porsi (" << rupiah(omzetMakanan) << ")\n";
    out << "  - Minuman         : " << qtyMinuman << " gelas (" << rupiah(omzetMinuman) << ")\n";
    out << "------------------------------------------------------\n";
    out << "Menu Terlaris:\n";
    if (rekapMenu.empty()) {
        out << "  (belum ada penjualan)\n";
    } else {
        for (size_t i = 0; i < rekapMenu.size(); i++) {
            out << "  " << (i + 1) << ". " << rekapMenu[i].nama_menu
                << " [" << rekapMenu[i].kategori << "] - "
                << rekapMenu[i].qty_terjual << " terjual ("
                << rupiah(rekapMenu[i].omzet) << ")\n";
        }
    }
    out << "======================================================\n";
    out.close();
}

void manajemenDataPenjualanOtomatis() {
    perbaruiLaporanPenjualanOtomatis();

    int totalTransaksi, totalOmzet;
    int trxHariIni, omzetHariIni;
    int omzetTunai, omzetTransfer, omzetQris;
    int qtyMakanan, omzetMakanan, qtyMinuman, omzetMinuman;
    vector<RekapMenuJual> rekapMenu;

    hitungStatistikPenjualan(
        totalTransaksi, totalOmzet,
        trxHariIni, omzetHariIni,
        omzetTunai, omzetTransfer, omzetQris,
        qtyMakanan, omzetMakanan, qtyMinuman, omzetMinuman,
        rekapMenu
    );

    cout << "\n======================================================\n";
    cout << "       MANAJEMEN DATA PENJUALAN OTOMATIS (ADMIN)\n";
    cout << "======================================================\n";
    cout << "Update Otomatis   : " << tanggalSekarang() << "\n";
    cout << "File Tersimpan    : laporan_penjualan.txt\n";
    cout << "------------------------------------------------------\n";
    cout << "Total Transaksi   : " << totalTransaksi << " transaksi\n";
    cout << "Total Omzet       : " << rupiah(totalOmzet) << "\n";
    cout << "------------------------------------------------------\n";
    cout << "Hari Ini (" << tanggalHariIni() << "):\n";
    cout << "  Jumlah Transaksi : " << trxHariIni << "\n";
    cout << "  Total Omzet      : " << rupiah(omzetHariIni) << "\n";
    cout << "------------------------------------------------------\n";
    cout << "Breakdown Metode Pembayaran:\n";
    cout << "  Tunai    : " << rupiah(omzetTunai) << "\n";
    cout << "  Transfer : " << rupiah(omzetTransfer) << "\n";
    cout << "  QRIS     : " << rupiah(omzetQris) << "\n";
    cout << "------------------------------------------------------\n";
    cout << "Breakdown Kategori Penjualan:\n";
    cout << "  Makanan  : " << qtyMakanan << " item (" << rupiah(omzetMakanan) << ")\n";
    cout << "  Minuman  : " << qtyMinuman << " item (" << rupiah(omzetMinuman) << ")\n";
    cout << "------------------------------------------------------\n";
    cout << "Peringkat Menu Terlaris:\n";
    if (rekapMenu.empty()) {
        cout << "  (belum ada data penjualan)\n";
    } else {
        cout << left << setw(4) << "No" << setw(20) << "Menu"
             << setw(10) << "Kategori" << setw(8) << "Terjual" << "Omzet\n";
        for (size_t i = 0; i < rekapMenu.size(); i++) {
            cout << left << setw(4) << (i + 1)
                 << setw(20) << rekapMenu[i].nama_menu
                 << setw(10) << rekapMenu[i].kategori
                 << setw(8) << rekapMenu[i].qty_terjual
                 << rupiah(rekapMenu[i].omzet) << "\n";
        }
    }
    cout << "======================================================\n";
}
