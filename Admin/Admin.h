// ==================================================
// NAMA FILE : Admin.h
// JENIS     : Header (.h) - Modul Autentikasi & Manajemen Admin
// ==================================================
#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include <vector>

using namespace std;

// Format admin.txt: id_admin|password|nama_admin
struct DataAdmin {
    string id_admin;
    string password;
    string nama_admin;
};

vector<DataAdmin> muatAdmin();
void simpanAdmin(const vector<DataAdmin>& daftar);
int cariAdmin(const vector<DataAdmin>& daftar, const string& id_admin);
bool loginAdmin(DataAdmin& adminAktif);
void tambahAdminBaru();
void tampilDaftarAdmin();
void kelolaAdmin();

#endif
