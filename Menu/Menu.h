// ==================================================
// NAMA FILE : Menu.h
// JENIS     : Header (.h) - Modul Menu Makanan & Minuman
// ==================================================
#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

using namespace std;

// Format menu.txt: id|nama|harga|stok|kategori
struct DataMenu {
    int id_menu;
    string nama_menu;
    int harga;
    int stok;
    string kategori; // "Makanan" atau "Minuman"
};

vector<DataMenu> muatMenu();
void simpanMenu(const vector<DataMenu>& daftar);
int cariMenu(const vector<DataMenu>& daftar, int id);
void tampilMenu();
void tampilMenuPembeliBarcode();
void cetakMenuDigitalHTML();
void tambahMenu();
void hapusMenu();
void ubahHargaMenu();
void ubahStokMenu();
void menuEditMenu();

#endif
