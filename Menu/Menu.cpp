// ==================================================
// NAMA FILE : Menu.cpp
// JENIS     : Implementasi (.cpp) - Modul Menu Makanan & Minuman
// ==================================================
#include "Menu.h"
#include "Struk.h"
#include "Util.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

static string tebakKategori(const string& nama) {
    string k = keHurufKecil(nama);
    if (k.find("es ") != string::npos || k.find("jus") != string::npos ||
        k.find("teh") != string::npos || k.find("kopi") != string::npos ||
        k.find("air") != string::npos || k.find("susu") != string::npos ||
        k.find("minum") != string::npos || k.find("soda") != string::npos ||
        k.find("matcha") != string::npos || k.find("coklat") != string::npos) {
        return "Minuman";
    }
    return "Makanan";
}

vector<DataMenu> muatMenu() {
    vector<DataMenu> daftar;
    ifstream file("menu.txt");
    string baris;

    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.size() < 4) continue;

        DataMenu m;
        m.id_menu   = atoi(p[0].c_str());
        m.nama_menu = p[1];
        m.harga     = atoi(p[2].c_str());
        m.stok      = atoi(p[3].c_str());
        m.kategori  = (p.size() >= 5 && !p[4].empty()) ? p[4] : tebakKategori(m.nama_menu);
        daftar.push_back(m);
    }
    file.close();

    // Kalau file belum ada, isi menu awal
    if (daftar.empty()) {
        const char* nama[] = {"Nasi Goreng", "Mie Ayam", "Ayam Geprek", "Es Teh Manis", "Jus Jeruk"};
        const char* kat[]  = {"Makanan", "Makanan", "Makanan", "Minuman", "Minuman"};
        int harga[] = {18000, 15000, 20000, 5000, 10000};
        for (int i = 0; i < 5; i++) {
            DataMenu m;
            m.id_menu   = i + 1;
            m.nama_menu = nama[i];
            m.harga     = harga[i];
            m.stok      = 20;
            m.kategori  = kat[i];
            daftar.push_back(m);
        }
        simpanMenu(daftar);
    }
    return daftar;
}

void simpanMenu(const vector<DataMenu>& daftar) {
    ofstream file("menu.txt");
    for (size_t i = 0; i < daftar.size(); i++) {
        file << daftar[i].id_menu << "|" << daftar[i].nama_menu << "|"
             << daftar[i].harga << "|" << daftar[i].stok << "|"
             << daftar[i].kategori << "\n";
    }
    file.close();
}

int cariMenu(const vector<DataMenu>& daftar, int id) {
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_menu == id) return (int)i;
    }
    return -1;
}

void tampilMenu() {
    vector<DataMenu> daftar = muatMenu();
    cout << "\n================== DAFTAR MENU ==================\n";
    if (daftar.empty()) {
        cout << "(belum ada menu tersedia)\n";
        return;
    }
    cout << left << setw(5) << "ID" << setw(20) << "Nama"
         << setw(11) << "Kategori" << setw(14) << "Harga" << "Stok\n";
    cout << "--------------------------------------------------------\n";
    for (size_t i = 0; i < daftar.size(); i++) {
        cout << left << setw(5) << daftar[i].id_menu
             << setw(20) << daftar[i].nama_menu
             << setw(11) << daftar[i].kategori
             << setw(14) << rupiah(daftar[i].harga)
             << daftar[i].stok << "\n";
    }
    cout << "--------------------------------------------------------\n";
}

void cetakMenuDigitalHTML() {
    vector<DataMenu> daftar = muatMenu();
    string namaFile = "menu_barcode_thebone.html";
    ofstream out(namaFile.c_str());

    out << "<!DOCTYPE html>\n<html lang=\"id\">\n<head>\n<meta charset=\"UTF-8\">\n";
    out << "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n";
    out << "<title>Menu Digital &amp; Barcode - THE BONE</title>\n";
    out << "<style>\n";
    out << "*{box-sizing:border-box;}\n";
    out << "body{font-family:'Segoe UI',Arial,sans-serif;background:#eef1f5;margin:0;padding:24px;color:#222;}\n";
    out << ".card{max-width:600px;margin:0 auto;background:#fff;padding:28px 30px;border-radius:12px;"
        << "box-shadow:0 6px 20px rgba(0,0,0,.1);border-top:6px solid #d35400;}\n";
    out << ".header{text-align:center;border-bottom:2px dashed #ccc;padding-bottom:14px;margin-bottom:18px;}\n";
    out << ".header h1{margin:0;font-size:28px;letter-spacing:2px;color:#d35400;}\n";
    out << ".header p{margin:4px 0 0;color:#666;font-size:13px;}\n";
    out << ".barcode-box{text-align:center;background:#fafafa;border:1px solid #e0e0e0;border-radius:10px;padding:16px;margin-bottom:20px;}\n";
    out << ".barcode-bars{display:inline-flex;align-items:flex-end;gap:2px;height:64px;padding:6px 12px;background:#fff;border:1px solid #ddd;}\n";
    out << ".bar{background:#111;height:100%;}\n";
    out << ".barcode-code{font-family:monospace;font-size:13px;letter-spacing:4px;margin-top:8px;color:#333;font-weight:bold;}\n";
    out << "h2{font-size:16px;color:#d35400;margin:18px 0 8px;border-bottom:2px solid #fdebd0;padding-bottom:4px;}\n";
    out << "table{width:100%;border-collapse:collapse;font-size:14px;margin-bottom:10px;}\n";
    out << "th{background:#fef5e7;text-align:left;padding:8px;border-bottom:2px solid #d35400;}\n";
    out << "td{padding:8px;border-bottom:1px dashed #e0e0e0;}\n";
    out << ".kanan{text-align:right;}\n";
    out << ".habis{color:#c0392b;font-weight:bold;}\n";
    out << ".tersedia{color:#27ae60;font-weight:bold;}\n";
    out << ".footer{text-align:center;margin-top:18px;font-size:12px;color:#666;border-top:2px dashed #ccc;padding-top:12px;}\n";
    out << "</style>\n</head>\n<body>\n";

    out << "<div class=\"card\">\n";
    out << "  <div class=\"header\">\n";
    out << "    <h1>THE BONE</h1>\n";
    out << "    <p>Menu Digital Pelanggan (Scan Barcode untuk Lihat Menu)</p>\n";
    out << "  </div>\n";

    int widths[] = {3,1,2,1,4,2,1,3,1,2,3,1,1,4,2,1,3,2,1,2,4,1,2,1,3,1,2,3,2,1,4,1,2,1,3};
    int nBars = (int)(sizeof(widths) / sizeof(widths[0]));
    out << "  <div class=\"barcode-box\">\n";
    out << "    <div class=\"barcode-bars\">\n";
    for (int i = 0; i < nBars; i++) {
        out << "      <div class=\"bar\" style=\"width:" << widths[i] << "px;\"></div>\n";
    }
    out << "    </div>\n";
    out << "    <div class=\"barcode-code\">THEBONE-MENU-2026</div>\n";
    out << "    <div style=\"font-size:12px;color:#777;margin-top:4px;\">Tunjukkan ID menu saat membuat pesanan di aplikasi kasir</div>\n";
    out << "  </div>\n";

    out << "  <h2>MAKANAN</h2>\n";
    out << "  <table><tr><th>ID</th><th>Nama Menu</th><th class=\"kanan\">Harga</th><th class=\"kanan\">Status</th></tr>\n";
    bool adaMakanan = false;
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].kategori == "Makanan") {
            adaMakanan = true;
            out << "    <tr><td>#" << daftar[i].id_menu << "</td><td>" << escapeHtml(daftar[i].nama_menu)
                << "</td><td class=\"kanan\">" << rupiah(daftar[i].harga) << "</td><td class=\"kanan\">";
            if (daftar[i].stok > 0) out << "<span class=\"tersedia\">Tersedia (" << daftar[i].stok << ")</span>";
            else out << "<span class=\"habis\">Habis</span>";
            out << "</td></tr>\n";
        }
    }
    if (!adaMakanan) out << "    <tr><td colspan=\"4\" style=\"text-align:center;color:#888;\">(Belum ada menu makanan)</td></tr>\n";
    out << "  </table>\n";

    out << "  <h2>MINUMAN</h2>\n";
    out << "  <table><tr><th>ID</th><th>Nama Menu</th><th class=\"kanan\">Harga</th><th class=\"kanan\">Status</th></tr>\n";
    bool adaMinuman = false;
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].kategori == "Minuman") {
            adaMinuman = true;
            out << "    <tr><td>#" << daftar[i].id_menu << "</td><td>" << escapeHtml(daftar[i].nama_menu)
                << "</td><td class=\"kanan\">" << rupiah(daftar[i].harga) << "</td><td class=\"kanan\">";
            if (daftar[i].stok > 0) out << "<span class=\"tersedia\">Tersedia (" << daftar[i].stok << ")</span>";
            else out << "<span class=\"habis\">Habis</span>";
            out << "</td></tr>\n";
        }
    }
    if (!adaMinuman) out << "    <tr><td colspan=\"4\" style=\"text-align:center;color:#888;\">(Belum ada menu minuman)</td></tr>\n";
    out << "  </table>\n";

    out << "  <div class=\"footer\">Diperbarui: " << escapeHtml(tanggalSekarang())
        << " | THE BONE Self-View Menu</div>\n";
    out << "</div>\n</body>\n</html>\n";
    out.close();

    cout << "Halaman Menu Digital & Barcode dibuat: " << namaFile << " (membuka browser...)\n";
    bukaBrowser(namaFile);
}

void tampilMenuPembeliBarcode() {
    cout << "\n========================================================\n";
    cout << "           BARCODE MENU PELANGGAN - THE BONE\n";
    cout << "========================================================\n";
    cout << "      || ||| | |||| || | ||| || |||| | ||| || | ||\n";
    cout << "      || ||| | |||| || | ||| || |||| | ||| || | ||\n";
    cout << "      || ||| | |||| || | ||| || |||| | ||| || | ||\n";
    cout << "              [ THEBONE-MENU-2026 ]\n";
    cout << "   Scan / buka barcode ini untuk melihat daftar menu.\n";
    cout << "========================================================\n";

    tampilMenu();

    int buka = bacaInt("Buka tampilan Barcode & Menu Digital di Browser? (1 = Ya, 0 = Tidak): ", 0, 1);
    if (buka == 1) {
        cetakMenuDigitalHTML();
    }
}

void tambahMenu() {
    vector<DataMenu> daftar = muatMenu();

    DataMenu m;
    m.id_menu = 1;
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_menu >= m.id_menu) m.id_menu = daftar[i].id_menu + 1;
    }

    m.nama_menu = bacaString("Nama menu : ");
    cout << "Kategori  : 1. Makanan  2. Minuman\n";
    int k = bacaInt("Pilih kategori (1-2): ", 1, 2);
    m.kategori  = (k == 1) ? "Makanan" : "Minuman";
    m.harga     = bacaInt("Harga     : ", 1000, 10000000);
    m.stok      = bacaInt("Stok      : ", 0, 100000);

    daftar.push_back(m);
    simpanMenu(daftar);
    cout << "Menu '" << m.nama_menu << "' (" << m.kategori
         << ") berhasil ditambahkan (ID " << m.id_menu << ").\n";
}

void hapusMenu() {
    vector<DataMenu> daftar = muatMenu();
    if (daftar.empty()) {
        cout << "Daftar menu kosong.\n";
        return;
    }

    tampilMenu();
    int id = bacaInt("Masukkan ID menu yang ingin dihapus (0 = batal): ", 0, 1000000);
    if (id == 0) return;

    int idx = cariMenu(daftar, id);
    if (idx == -1) {
        cout << "ID menu tidak ditemukan.\n";
        return;
    }

    cout << "Yakin ingin menghapus menu '" << daftar[idx].nama_menu
         << "' (" << rupiah(daftar[idx].harga) << ")?\n";
    int ok = bacaInt("Konfirmasi hapus (1 = Ya, 2 = Batal): ", 1, 2);
    if (ok == 1) {
        string namaTerhapus = daftar[idx].nama_menu;
        daftar.erase(daftar.begin() + idx);
        simpanMenu(daftar);
        cout << "Menu '" << namaTerhapus << "' berhasil dihapus.\n";
    } else {
        cout << "Penghapusan menu dibatalkan.\n";
    }
}

void ubahHargaMenu() {
    vector<DataMenu> daftar = muatMenu();
    if (daftar.empty()) {
        cout << "Daftar menu kosong.\n";
        return;
    }

    tampilMenu();
    int id = bacaInt("Masukkan ID menu yang ingin diubah harganya (0 = batal): ", 0, 1000000);
    if (id == 0) return;

    int idx = cariMenu(daftar, id);
    if (idx == -1) {
        cout << "ID menu tidak ditemukan.\n";
        return;
    }

    cout << "Menu terpilih : " << daftar[idx].nama_menu << "\n";
    cout << "Harga lama    : " << rupiah(daftar[idx].harga) << "\n";
    int hargaBaru = bacaInt("Harga baru    : ", 1000, 10000000);

    daftar[idx].harga = hargaBaru;
    simpanMenu(daftar);
    cout << "Harga menu '" << daftar[idx].nama_menu
         << "' berhasil diubah menjadi " << rupiah(hargaBaru) << ".\n";
}

void ubahStokMenu() {
    vector<DataMenu> daftar = muatMenu();
    if (daftar.empty()) {
        cout << "Daftar menu kosong.\n";
        return;
    }

    tampilMenu();
    int id = bacaInt("Masukkan ID menu yang ingin diubah stoknya (0 = batal): ", 0, 1000000);
    if (id == 0) return;

    int idx = cariMenu(daftar, id);
    if (idx == -1) {
        cout << "ID menu tidak ditemukan.\n";
        return;
    }

    cout << "Menu terpilih : " << daftar[idx].nama_menu << " (Stok saat ini: " << daftar[idx].stok << ")\n";
    int stokBaru = bacaInt("Stok baru     : ", 0, 100000);

    daftar[idx].stok = stokBaru;
    simpanMenu(daftar);
    cout << "Stok menu '" << daftar[idx].nama_menu << "' berhasil diubah menjadi " << stokBaru << ".\n";
}

void menuEditMenu() {
    int pil;
    do {
        cout << "\n============= EDIT MENU =============\n";
        cout << "1. Tambah Menu\n";
        cout << "2. Hapus Menu\n";
        cout << "3. Ubah Harga Menu\n";
        cout << "4. Ubah Stok Menu\n";
        cout << "5. Lihat Daftar Menu\n";
        cout << "0. Kembali ke Menu Admin\n";
        pil = bacaInt("Pilih menu: ", 0, 5);

        switch (pil) {
            case 1: tambahMenu(); break;
            case 2: hapusMenu(); break;
            case 3: ubahHargaMenu(); break;
            case 4: ubahStokMenu(); break;
            case 5: tampilMenu(); break;
            case 0: break;
        }
    } while (pil != 0);
}

