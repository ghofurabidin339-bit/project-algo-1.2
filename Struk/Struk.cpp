// ==================================================
// NAMA FILE : Struk.cpp
// JENIS     : Implementasi (.cpp) - Modul Cetak Struk, Catatan Harian & Struk Makanan/Minuman
// ==================================================
#include "Struk.h"
#include "Pelanggan.h"
#include "Meja.h"
#include "Util.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

void bukaBrowser(const string& namaFile) {
#ifdef _WIN32
    string perintah = "start \"\" \"" + namaFile + "\"";
#elif defined(__APPLE__)
    string perintah = "open \"" + namaFile + "\"";
#else
    string perintah = "xdg-open \"" + namaFile + "\" >/dev/null 2>&1 &";
#endif
    system(perintah.c_str());
}

void cetakStrukKonsol(const DataTransaksi& t) {
    Pesanan p;
    if (!muatPesanan(t.id_pesanan, p)) {
        cout << "Data pesanan untuk struk tidak ditemukan.\n";
        return;
    }

    vector<DataPelanggan> pel = muatPelanggan();
    int idx = cariPelanggan(pel, p.id_pelanggan);
    string namaPel = (idx >= 0) ? pel[idx].nama_pelanggan : "-";

    cout << "\n================================================\n";
    cout << "             THE BONE - STRUK BELANJA\n";
    cout << "================================================\n";
    cout << "No. Struk   : #STRUK-" << t.id_transaksi << "\n";
    cout << "Tanggal     : " << t.tanggal << "\n";
    cout << "Pelanggan   : " << namaPel << "\n";
    cout << "Layanan     : " << formatLayananMeja(p.layanan) << "\n";
    cout << "Metode      : " << t.metode << "\n";
    cout << "------------------------------------------------\n";
    cout << left << setw(20) << "Menu" << setw(5) << "Qty"
         << setw(12) << "Harga" << "Subtotal\n";
    cout << "------------------------------------------------\n";
    for (size_t i = 0; i < p.item.size(); i++) {
        cout << left << setw(20) << p.item[i].nama_menu
             << setw(5) << p.item[i].jumlah
             << setw(12) << rupiah(p.item[i].harga)
             << rupiah(p.item[i].harga * p.item[i].jumlah) << "\n";
    }
    cout << "------------------------------------------------\n";
    cout << "TOTAL BAYAR : " << rupiah(t.total) << "\n";
    cout << "Bayar       : " << rupiah(t.bayar) << "\n";
    cout << "Kembalian   : " << rupiah(t.kembali) << "\n";
    cout << "================================================\n";
}

void cetakStrukWeb(const DataTransaksi& t) {
    DataStruk s;
    s.transaksi = t;

    if (!muatPesanan(t.id_pesanan, s.pesanan)) {
        cout << "Data pesanan untuk struk tidak ditemukan.\n";
        return;
    }

    vector<DataPelanggan> pel = muatPelanggan();
    int idx = cariPelanggan(pel, s.pesanan.id_pelanggan);
    s.nama_pelanggan = (idx >= 0) ? pel[idx].nama_pelanggan : "-";
    s.no_wa          = (idx >= 0) ? pel[idx].no_wa : "-";

    string infoLayanan = formatLayananMeja(s.pesanan.layanan);
    string namaFile = "struk_" + intKeStr(t.id_transaksi) + ".html";
    ofstream out(namaFile.c_str());

    out << "<!DOCTYPE html>\n<html lang=\"id\">\n<head>\n<meta charset=\"UTF-8\">\n";
    out << "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n";
    out << "<title>Struk Belanjaan #STRUK-" << t.id_transaksi << " - THE BONE</title>\n";
    out << "<style>\n";
    out << "*{box-sizing:border-box;}\n";
    out << "body{font-family:'Segoe UI',Arial,sans-serif;background:#eef1f5;margin:0;padding:24px;color:#222;}\n";
    out << ".struk{max-width:480px;margin:0 auto;background:#fff;padding:28px 30px;border-radius:12px;"
        << "box-shadow:0 6px 20px rgba(0,0,0,.1);border-top:6px solid #d35400;}\n";
    out << ".header{text-align:center;border-bottom:2px dashed #ccc;padding-bottom:14px;margin-bottom:16px;}\n";
    out << ".header h1{margin:0;font-size:26px;letter-spacing:2px;color:#d35400;}\n";
    out << ".header p{margin:4px 0 0;color:#666;font-size:13px;}\n";
    out << ".badge{display:inline-block;padding:3px 10px;border-radius:12px;font-size:11px;font-weight:bold;margin-top:6px;}\n";
    out << ".badge-dinein{background:#fdebd0;color:#b94a00;}\n";
    out << ".badge-takeaway{background:#d6eaf8;color:#1b4f72;}\n";
    out << ".meta{width:100%;font-size:13px;margin-bottom:14px;}\n";
    out << ".meta td{padding:3px 0;vertical-align:top;}\n";
    out << ".meta td:first-child{color:#666;width:38%;}\n";
    out << ".meta td:last-child{font-weight:600;text-align:right;}\n";
    out << "table.item{width:100%;border-collapse:collapse;font-size:13px;margin-top:8px;}\n";
    out << "table.item th{border-top:2px solid #333;border-bottom:1px solid #333;padding:8px 4px;text-align:left;}\n";
    out << "table.item td{padding:7px 4px;border-bottom:1px dashed #e0e0e0;}\n";
    out << ".kanan{text-align:right;}\n";
    out << ".ringkasan{width:100%;font-size:14px;margin-top:12px;border-top:2px solid #333;padding-top:8px;}\n";
    out << ".ringkasan td{padding:4px 2px;}\n";
    out << ".ringkasan .grand td{font-size:17px;font-weight:bold;color:#d35400;padding-top:8px;}\n";
    out << ".footer{text-align:center;margin-top:20px;border-top:2px dashed #ccc;padding-top:14px;}\n";
    out << ".lunas{display:inline-block;padding:5px 18px;border:2px solid #27ae60;color:#27ae60;"
        << "font-weight:bold;border-radius:6px;letter-spacing:2px;font-size:14px;}\n";
    out << ".terima-kasih{color:#666;font-size:12px;margin-top:10px;}\n";
    out << ".aksi{text-align:center;margin-top:18px;}\n";
    out << ".btn-print{background:#d35400;color:#fff;border:none;padding:10px 22px;border-radius:6px;"
        << "font-size:14px;font-weight:bold;cursor:pointer;}\n";
    out << ".btn-print:hover{background:#ba4a00;}\n";
    out << "@media print{body{background:#fff;padding:0;}.struk{box-shadow:none;border-top:none;max-width:100%;}.aksi{display:none;}}\n";
    out << "</style>\n</head>\n<body>\n";

    out << "<div class=\"struk\">\n";
    out << "  <div class=\"header\">\n";
    out << "    <h1>THE BONE</h1>\n";
    out << "    <p>Struk Belanjaan &amp; Bukti Pembayaran</p>\n";
    if (s.pesanan.layanan.tipe_pesanan == "Makan di Sini") {
        out << "    <span class=\"badge badge-dinein\">" << escapeHtml(infoLayanan) << "</span>\n";
    } else {
        out << "    <span class=\"badge badge-takeaway\">" << escapeHtml(infoLayanan) << "</span>\n";
    }
    out << "  </div>\n";

    out << "  <table class=\"meta\">\n";
    out << "    <tr><td>No. Struk</td><td>#STRUK-" << t.id_transaksi << "</td></tr>\n";
    out << "    <tr><td>Tanggal</td><td>" << escapeHtml(t.tanggal) << "</td></tr>\n";
    out << "    <tr><td>ID Pesanan</td><td>#" << t.id_pesanan << "</td></tr>\n";
    out << "    <tr><td>Pelanggan</td><td>" << escapeHtml(s.nama_pelanggan) << "</td></tr>\n";
    out << "    <tr><td>No. WA</td><td>" << escapeHtml(s.no_wa) << "</td></tr>\n";
    out << "    <tr><td>Layanan</td><td>" << escapeHtml(infoLayanan) << "</td></tr>\n";
    out << "    <tr><td>Metode Bayar</td><td>" << escapeHtml(t.metode) << "</td></tr>\n";
    out << "  </table>\n";

    out << "  <table class=\"item\">\n";
    out << "    <tr><th>Menu</th><th class=\"kanan\">Qty</th><th class=\"kanan\">Harga</th><th class=\"kanan\">Subtotal</th></tr>\n";
    for (size_t i = 0; i < s.pesanan.item.size(); i++) {
        out << "    <tr><td>" << escapeHtml(s.pesanan.item[i].nama_menu) << "</td>"
            << "<td class=\"kanan\">" << s.pesanan.item[i].jumlah << "</td>"
            << "<td class=\"kanan\">" << rupiah(s.pesanan.item[i].harga) << "</td>"
            << "<td class=\"kanan\">" << rupiah(s.pesanan.item[i].harga * s.pesanan.item[i].jumlah) << "</td></tr>\n";
    }
    out << "  </table>\n";

    out << "  <table class=\"ringkasan\">\n";
    out << "    <tr class=\"grand\"><td>TOTAL BAYAR</td><td class=\"kanan\">" << rupiah(t.total) << "</td></tr>\n";
    out << "    <tr><td>Bayar (" << escapeHtml(t.metode) << ")</td><td class=\"kanan\">" << rupiah(t.bayar) << "</td></tr>\n";
    out << "    <tr><td>Kembalian</td><td class=\"kanan\">" << rupiah(t.kembali) << "</td></tr>\n";
    out << "  </table>\n";

    out << "  <div class=\"footer\">\n";
    out << "    <div class=\"lunas\">LUNAS</div>\n";
    out << "    <p class=\"terima-kasih\">Terima kasih sudah memesan di THE BONE!<br>"
        << "Simpan struk ini sebagai bukti pembayaran.</p>\n";
    out << "  </div>\n";

    out << "  <div class=\"aksi\">\n";
    out << "    <button class=\"btn-print\" onclick=\"window.print()\">Cetak / Print Struk</button>\n";
    out << "  </div>\n";
    out << "</div>\n</body>\n</html>\n";
    out.close();

    cout << "Struk web dibuat: " << namaFile << " (membuka browser...)\n";
    bukaBrowser(namaFile);
}

void cetakUlangStrukWeb() {
    tampilRiwayat();
    vector<DataTransaksi> daftar = muatTransaksi();
    if (daftar.empty()) return;

    int id = bacaInt("ID transaksi untuk cetak struk (0 = batal): ", 0, 1000000);
    if (id == 0) return;

    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_transaksi == id) {
            cetakStrukKonsol(daftar[i]);
            int web = bacaInt("Cetak / buka versi Struk Web (HTML)? (1 = Ya, 0 = Tidak): ", 0, 1);
            if (web == 1) cetakStrukWeb(daftar[i]);
            return;
        }
    }
    cout << "ID transaksi tidak ditemukan.\n";
}

void cetakCatatanBelanjaHarian() {
    vector<DataTransaksi> semua = muatTransaksi();
    if (semua.empty()) {
        cout << "Belum ada data transaksi.\n";
        return;
    }

    string defaultTgl = tanggalHariIni();
    string tgl = bacaStringOpsional("Masukkan tanggal (dd-mm-yyyy, tekan Enter untuk hari ini [" + defaultTgl + "]): ");
    if (tgl.empty()) tgl = defaultTgl;

    vector<DataTransaksi> harian;
    for (size_t i = 0; i < semua.size(); i++) {
        if (semua[i].tanggal.size() >= 10 && semua[i].tanggal.substr(0, 10) == tgl) {
            harian.push_back(semua[i]);
        }
    }

    cout << "\n===================================================================\n";
    cout << "          CATATAN BELANJA HARIAN (STRUK HARIAN) - THE BONE\n";
    cout << "===================================================================\n";
    cout << "Tanggal : " << tgl << "\n";

    if (harian.empty()) {
        cout << "(Tidak ada transaksi pada tanggal " << tgl << ")\n";
        cout << "===================================================================\n";
        return;
    }

    vector<DataPelanggan> pel = muatPelanggan();
    int totalOmzet = 0;
    int omzetTunai = 0, omzetTransfer = 0, omzetQris = 0;
    int totalItem = 0;

    cout << "-------------------------------------------------------------------\n";
    cout << left << setw(10) << "No.Struk" << setw(8) << "Jam"
         << setw(16) << "Pelanggan" << setw(10) << "Metode" << "Total\n";
    cout << "-------------------------------------------------------------------\n";

    for (size_t i = 0; i < harian.size(); i++) {
        const DataTransaksi& t = harian[i];
        Pesanan p;
        string namaPel = "-";
        if (muatPesanan(t.id_pesanan, p)) {
            int idx = cariPelanggan(pel, p.id_pelanggan);
            if (idx >= 0) namaPel = pel[idx].nama_pelanggan;
            for (size_t j = 0; j < p.item.size(); j++) totalItem += p.item[j].jumlah;
        }
        string jam = (t.tanggal.size() >= 16) ? t.tanggal.substr(11, 5) : "-";

        cout << left << setw(10) << ("#" + intKeStr(t.id_transaksi))
             << setw(8) << jam
             << setw(16) << namaPel.substr(0, 15)
             << setw(10) << t.metode
             << rupiah(t.total) << "\n";

        totalOmzet += t.total;
        if (t.metode == "Tunai")         omzetTunai    += t.total;
        else if (t.metode == "Transfer") omzetTransfer += t.total;
        else                             omzetQris     += t.total;
    }

    cout << "-------------------------------------------------------------------\n";
    cout << "Jumlah Transaksi : " << harian.size() << " transaksi (" << totalItem << " item terjual)\n";
    cout << "TOTAL OMZET HARI : " << rupiah(totalOmzet) << "\n";
    cout << "Rincian Bayar    : Tunai " << rupiah(omzetTunai)
         << " | Transfer " << rupiah(omzetTransfer)
         << " | QRIS " << rupiah(omzetQris) << "\n";
    cout << "===================================================================\n";

    int web = bacaInt("Cetak Struk Catatan Belanja Harian ke Browser (HTML)? (1 = Ya, 0 = Tidak): ", 0, 1);
    if (web == 1) {
        string namaFile = "catatan_harian_" + tgl + ".html";
        ofstream out(namaFile.c_str());
        out << "<!DOCTYPE html>\n<html lang=\"id\">\n<head>\n<meta charset=\"UTF-8\">\n";
        out << "<title>Catatan Belanja Harian " << escapeHtml(tgl) << " - THE BONE</title>\n";
        out << "<style>\n"
            << "body{font-family:'Segoe UI',Arial,sans-serif;background:#eef1f5;margin:0;padding:24px;color:#222;}\n"
            << ".card{max-width:640px;margin:0 auto;background:#fff;padding:28px;border-radius:12px;"
            << "box-shadow:0 6px 20px rgba(0,0,0,.1);border-top:6px solid #d35400;}\n"
            << ".header{text-align:center;border-bottom:2px dashed #ccc;padding-bottom:14px;margin-bottom:16px;}\n"
            << ".header h1{margin:0;color:#d35400;letter-spacing:2px;}\n"
            << "table{width:100%;border-collapse:collapse;font-size:13px;margin-top:10px;}\n"
            << "th{border-top:2px solid #333;border-bottom:1px solid #333;padding:8px 6px;text-align:left;}\n"
            << "td{padding:7px 6px;border-bottom:1px dashed #e0e0e0;}\n"
            << ".kanan{text-align:right;}\n"
            << ".summary{margin-top:16px;padding:14px;background:#fef5e7;border-radius:8px;font-size:14px;}\n"
            << ".grand{font-size:18px;font-weight:bold;color:#d35400;margin-top:6px;}\n"
            << ".aksi{text-align:center;margin-top:18px;}\n"
            << ".btn{background:#d35400;color:#fff;border:none;padding:10px 22px;border-radius:6px;font-weight:bold;cursor:pointer;}\n"
            << "@media print{body{background:#fff;padding:0;}.card{box-shadow:none;border-top:none;}.aksi{display:none;}}\n"
            << "</style>\n</head>\n<body>\n<div class=\"card\">\n";
        out << "  <div class=\"header\"><h1>THE BONE</h1><p>Catatan Belanja Harian (Struk Harian) - "
            << escapeHtml(tgl) << "</p></div>\n";
        out << "  <table><tr><th>No. Struk</th><th>Jam</th><th>Pelanggan</th><th>Metode</th><th class=\"kanan\">Total</th></tr>\n";
        for (size_t i = 0; i < harian.size(); i++) {
            const DataTransaksi& t = harian[i];
            Pesanan p;
            string namaPel = "-";
            if (muatPesanan(t.id_pesanan, p)) {
                int idx = cariPelanggan(pel, p.id_pelanggan);
                if (idx >= 0) namaPel = pel[idx].nama_pelanggan;
            }
            string jam = (t.tanggal.size() >= 16) ? t.tanggal.substr(11, 5) : "-";
            out << "    <tr><td>#STRUK-" << t.id_transaksi << "</td><td>" << escapeHtml(jam)
                << "</td><td>" << escapeHtml(namaPel) << "</td><td>" << escapeHtml(t.metode)
                << "</td><td class=\"kanan\">" << rupiah(t.total) << "</td></tr>\n";
        }
        out << "  </table>\n";
        out << "  <div class=\"summary\">\n";
        out << "    <div>Jumlah Transaksi: <b>" << harian.size() << "</b> (" << totalItem << " item terjual)</div>\n";
        out << "    <div>Tunai: " << rupiah(omzetTunai) << " | Transfer: " << rupiah(omzetTransfer)
            << " | QRIS: " << rupiah(omzetQris) << "</div>\n";
        out << "    <div class=\"grand\">TOTAL OMZET HARIAN: " << rupiah(totalOmzet) << "</div>\n";
        out << "  </div>\n";
        out << "  <div class=\"aksi\"><button class=\"btn\" onclick=\"window.print()\">Cetak Catatan Harian</button></div>\n";
        out << "</div>\n</body>\n</html>\n";
        out.close();

        cout << "Struk catatan harian dibuat: " << namaFile << " (membuka browser...)\n";
        bukaBrowser(namaFile);
    }
}

void cetakStrukMakananMinuman() {
    vector<DataTransaksi> semua = muatTransaksi();
    if (semua.empty()) {
        cout << "Belum ada data transaksi.\n";
        return;
    }

    cout << "\n===== STRUK PEMBELIAN MAKANAN / MINUMAN =====\n";
    cout << "1. Per Transaksi (Rincian Makanan & Minuman per Struk)\n";
    cout << "2. Rekap Harian (Semua Pembelian Makanan & Minuman Hari Ini / Tanggal Pilihan)\n";
    cout << "0. Kembali\n";
    int mode = bacaInt("Pilih mode (0-2): ", 0, 2);
    if (mode == 0) return;

    vector<ItemPesanan> listMakanan;
    vector<ItemPesanan> listMinuman;
    string judulPeriode;
    string suffixFile;

    if (mode == 1) {
        tampilRiwayat();
        int id = bacaInt("Masukkan ID Transaksi (0 = batal): ", 0, 1000000);
        if (id == 0) return;

        int idxTrx = -1;
        for (size_t i = 0; i < semua.size(); i++) {
            if (semua[i].id_transaksi == id) { idxTrx = (int)i; break; }
        }
        if (idxTrx == -1) {
            cout << "ID transaksi tidak ditemukan.\n";
            return;
        }

        Pesanan p;
        if (!muatPesanan(semua[idxTrx].id_pesanan, p)) {
            cout << "Detail pesanan tidak ditemukan.\n";
            return;
        }

        for (size_t i = 0; i < p.item.size(); i++) {
            if (p.item[i].kategori == "Minuman") listMinuman.push_back(p.item[i]);
            else listMakanan.push_back(p.item[i]);
        }
        judulPeriode = "Transaksi #STRUK-" + intKeStr(id) + " (" + semua[idxTrx].tanggal + ")";
        suffixFile   = "trx_" + intKeStr(id);
    } else {
        string defaultTgl = tanggalHariIni();
        string tgl = bacaStringOpsional("Masukkan tanggal (dd-mm-yyyy, Enter = hari ini [" + defaultTgl + "]): ");
        if (tgl.empty()) tgl = defaultTgl;

        for (size_t i = 0; i < semua.size(); i++) {
            if (semua[i].tanggal.size() >= 10 && semua[i].tanggal.substr(0, 10) == tgl) {
                Pesanan p;
                if (muatPesanan(semua[i].id_pesanan, p)) {
                    for (size_t j = 0; j < p.item.size(); j++) {
                        if (p.item[j].kategori == "Minuman") listMinuman.push_back(p.item[j]);
                        else listMakanan.push_back(p.item[j]);
                    }
                }
            }
        }
        judulPeriode = "Rekap Harian Tanggal " + tgl;
        suffixFile   = "harian_" + tgl;
    }

    int totalMakanan = 0, qtyMakanan = 0;
    int totalMinuman = 0, qtyMinuman = 0;

    cout << "\n==========================================================\n";
    cout << "       STRUK PEMBELIAN MAKANAN & MINUMAN - THE BONE\n";
    cout << "==========================================================\n";
    cout << "Periode : " << judulPeriode << "\n";

    cout << "\n--- [1] PEMBELIAN MAKANAN ---\n";
    if (listMakanan.empty()) {
        cout << "  (Tidak ada item makanan)\n";
    } else {
        cout << left << setw(22) << "Nama Makanan" << setw(6) << "Qty"
             << setw(14) << "Harga" << "Subtotal\n";
        for (size_t i = 0; i < listMakanan.size(); i++) {
            int sub = listMakanan[i].harga * listMakanan[i].jumlah;
            qtyMakanan   += listMakanan[i].jumlah;
            totalMakanan += sub;
            cout << left << setw(22) << listMakanan[i].nama_menu
                 << setw(6) << listMakanan[i].jumlah
                 << setw(14) << rupiah(listMakanan[i].harga)
                 << rupiah(sub) << "\n";
        }
        cout << "Subtotal Makanan (" << qtyMakanan << " item) : " << rupiah(totalMakanan) << "\n";
    }

    cout << "\n--- [2] PEMBELIAN MINUMAN ---\n";
    if (listMinuman.empty()) {
        cout << "  (Tidak ada item minuman)\n";
    } else {
        cout << left << setw(22) << "Nama Minuman" << setw(6) << "Qty"
             << setw(14) << "Harga" << "Subtotal\n";
        for (size_t i = 0; i < listMinuman.size(); i++) {
            int sub = listMinuman[i].harga * listMinuman[i].jumlah;
            qtyMinuman   += listMinuman[i].jumlah;
            totalMinuman += sub;
            cout << left << setw(22) << listMinuman[i].nama_menu
                 << setw(6) << listMinuman[i].jumlah
                 << setw(14) << rupiah(listMinuman[i].harga)
                 << rupiah(sub) << "\n";
        }
        cout << "Subtotal Minuman (" << qtyMinuman << " item) : " << rupiah(totalMinuman) << "\n";
    }

    cout << "----------------------------------------------------------\n";
    cout << "TOTAL MAKANAN + MINUMAN : " << rupiah(totalMakanan + totalMinuman) << "\n";
    cout << "==========================================================\n";

    int web = bacaInt("Cetak Struk Makanan & Minuman ke Browser (HTML)? (1 = Ya, 0 = Tidak): ", 0, 1);
    if (web == 1) {
        string namaFile = "struk_makanan_minuman_" + suffixFile + ".html";
        ofstream out(namaFile.c_str());
        out << "<!DOCTYPE html>\n<html lang=\"id\">\n<head>\n<meta charset=\"UTF-8\">\n";
        out << "<title>Struk Makanan &amp; Minuman - THE BONE</title>\n";
        out << "<style>\n"
            << "body{font-family:'Segoe UI',Arial,sans-serif;background:#eef1f5;margin:0;padding:24px;color:#222;}\n"
            << ".card{max-width:560px;margin:0 auto;background:#fff;padding:28px;border-radius:12px;"
            << "box-shadow:0 6px 20px rgba(0,0,0,.1);border-top:6px solid #d35400;}\n"
            << ".header{text-align:center;border-bottom:2px dashed #ccc;padding-bottom:12px;margin-bottom:16px;}\n"
            << ".header h1{margin:0;color:#d35400;letter-spacing:2px;}\n"
            << "h2{font-size:15px;color:#b94a00;margin:16px 0 6px;border-bottom:2px solid #fdebd0;padding-bottom:4px;}\n"
            << "table{width:100%;border-collapse:collapse;font-size:13px;}\n"
            << "th{background:#fef5e7;padding:7px 6px;text-align:left;border-bottom:1px solid #d35400;}\n"
            << "td{padding:6px;border-bottom:1px dashed #e0e0e0;}\n"
            << ".kanan{text-align:right;}\n"
            << ".sub{text-align:right;font-weight:bold;margin-top:6px;font-size:13px;}\n"
            << ".grand{margin-top:16px;padding:12px;background:#fef5e7;border-radius:8px;text-align:right;"
            << "font-size:17px;font-weight:bold;color:#d35400;}\n"
            << ".aksi{text-align:center;margin-top:18px;}\n"
            << ".btn{background:#d35400;color:#fff;border:none;padding:10px 22px;border-radius:6px;font-weight:bold;cursor:pointer;}\n"
            << "@media print{body{background:#fff;padding:0;}.card{box-shadow:none;border-top:none;}.aksi{display:none;}}\n"
            << "</style>\n</head>\n<body>\n<div class=\"card\">\n";
        out << "  <div class=\"header\"><h1>THE BONE</h1><p>Struk Pembelian Makanan &amp; Minuman<br>"
            << escapeHtml(judulPeriode) << "</p></div>\n";

        out << "  <h2>MAKANAN</h2>\n  <table><tr><th>Menu</th><th class=\"kanan\">Qty</th><th class=\"kanan\">Harga</th><th class=\"kanan\">Subtotal</th></tr>\n";
        if (listMakanan.empty()) {
            out << "    <tr><td colspan=\"4\" style=\"text-align:center;color:#888;\">(Tidak ada item makanan)</td></tr>\n";
        } else {
            for (size_t i = 0; i < listMakanan.size(); i++) {
                out << "    <tr><td>" << escapeHtml(listMakanan[i].nama_menu) << "</td><td class=\"kanan\">"
                    << listMakanan[i].jumlah << "</td><td class=\"kanan\">" << rupiah(listMakanan[i].harga)
                    << "</td><td class=\"kanan\">" << rupiah(listMakanan[i].harga * listMakanan[i].jumlah) << "</td></tr>\n";
            }
        }
        out << "  </table>\n  <div class=\"sub\">Subtotal Makanan (" << qtyMakanan << " item): " << rupiah(totalMakanan) << "</div>\n";

        out << "  <h2>MINUMAN</h2>\n  <table><tr><th>Menu</th><th class=\"kanan\">Qty</th><th class=\"kanan\">Harga</th><th class=\"kanan\">Subtotal</th></tr>\n";
        if (listMinuman.empty()) {
            out << "    <tr><td colspan=\"4\" style=\"text-align:center;color:#888;\">(Tidak ada item minuman)</td></tr>\n";
        } else {
            for (size_t i = 0; i < listMinuman.size(); i++) {
                out << "    <tr><td>" << escapeHtml(listMinuman[i].nama_menu) << "</td><td class=\"kanan\">"
                    << listMinuman[i].jumlah << "</td><td class=\"kanan\">" << rupiah(listMinuman[i].harga)
                    << "</td><td class=\"kanan\">" << rupiah(listMinuman[i].harga * listMinuman[i].jumlah) << "</td></tr>\n";
            }
        }
        out << "  </table>\n  <div class=\"sub\">Subtotal Minuman (" << qtyMinuman << " item): " << rupiah(totalMinuman) << "</div>\n";

        out << "  <div class=\"grand\">TOTAL PEMBELIAN: " << rupiah(totalMakanan + totalMinuman) << "</div>\n";
        out << "  <div class=\"aksi\"><button class=\"btn\" onclick=\"window.print()\">Cetak Struk</button></div>\n";
        out << "</div>\n</body>\n</html>\n";
        out.close();

        cout << "Struk Makanan & Minuman dibuat: " << namaFile << " (membuka browser...)\n";
        bukaBrowser(namaFile);
    }
}

void menuStrukAdmin() {
    int pil;
    do {
        cout << "\n========= CETAK STRUK & CATATAN BELANJA =========\n";
        cout << "1. Cetak Struk Belanja (Per Transaksi)\n";
        cout << "2. Catatan Belanja Harian (Struk Harian)\n";
        cout << "3. Struk Pembelian Makanan / Minuman\n";
        cout << "0. Kembali ke Menu Admin\n";
        pil = bacaInt("Pilih menu: ", 0, 3);

        switch (pil) {
            case 1: cetakUlangStrukWeb(); break;
            case 2: cetakCatatanBelanjaHarian(); break;
            case 3: cetakStrukMakananMinuman(); break;
            case 0: break;
        }
    } while (pil != 0);
}
