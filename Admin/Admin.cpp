// ==================================================
// NAMA FILE : Admin.cpp
// JENIS     : Implementasi (.cpp) - Modul Autentikasi & Manajemen Admin
// ==================================================
#include "Admin.h"
#include "Util.h"

#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

vector<DataAdmin> muatAdmin() {
    vector<DataAdmin> daftar;
    ifstream file("admin.txt");
    string baris;

    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.size() < 3) continue;

        DataAdmin a;
        a.id_admin   = p[0];
        a.password   = p[1];
        a.nama_admin = p[2];
        daftar.push_back(a);
    }
    file.close();

    // Jika belum ada akun admin, buat akun default
    if (daftar.empty()) {
        DataAdmin def;
        def.id_admin   = "admin";
        def.password   = "admin123";
        def.nama_admin = "Admin Utama";
        daftar.push_back(def);
        simpanAdmin(daftar);
    }
    return daftar;
}

void simpanAdmin(const vector<DataAdmin>& daftar) {
    ofstream file("admin.txt");
    for (size_t i = 0; i < daftar.size(); i++) {
        file << daftar[i].id_admin << "|"
             << daftar[i].password << "|"
             << daftar[i].nama_admin << "\n";
    }
    file.close();
}

int cariAdmin(const vector<DataAdmin>& daftar, const string& id_admin) {
    string target = keHurufKecil(id_admin);
    for (size_t i = 0; i < daftar.size(); i++) {
        if (keHurufKecil(daftar[i].id_admin) == target) {
            return (int)i;
        }
    }
    return -1;
}

bool loginAdmin(DataAdmin& adminAktif) {
    vector<DataAdmin> daftar = muatAdmin();
    const int maksCoba = 3;

    cout << "\n=====================================\n";
    cout << "          VERIFIKASI ADMIN\n";
    cout << "=====================================\n";
    cout << "(Default awal -> ID/Username: admin | Password: admin123)\n";

    for (int coba = 1; coba <= maksCoba; coba++) {
        string id = bacaString("ID / Username Admin : ");
        string pw = bacaString("Password            : ");

        int idx = cariAdmin(daftar, id);
        if (idx >= 0 && daftar[idx].password == pw) {
            adminAktif = daftar[idx];
            cout << "Login berhasil! Selamat datang, " << adminAktif.nama_admin << ".\n";
            return true;
        }

        cout << "ID/Username atau Password salah! (Percobaan "
             << coba << "/" << maksCoba << ")\n";
    }

    cout << "Terlalu banyak percobaan gagal. Kembali ke menu awal.\n";
    return false;
}

void tambahAdminBaru() {
    vector<DataAdmin> daftar = muatAdmin();

    cout << "\n========== TAMBAH ADMIN BARU ==========\n";
    string id = bacaString("ID / Username Admin Baru : ");

    if (cariAdmin(daftar, id) != -1) {
        cout << "Gagal: ID/Username '" << id << "' sudah terdaftar.\n";
        return;
    }

    string nama = bacaString("Nama Lengkap Admin       : ");
    string pw   = bacaString("Password                 : ");
    string pw2  = bacaString("Konfirmasi Password      : ");

    if (pw != pw2) {
        cout << "Gagal: Konfirmasi password tidak cocok.\n";
        return;
    }

    DataAdmin baru;
    baru.id_admin   = id;
    baru.password   = pw;
    baru.nama_admin = nama;

    daftar.push_back(baru);
    simpanAdmin(daftar);
    cout << "Admin baru '" << baru.nama_admin << "' (ID: " << baru.id_admin
         << ") berhasil ditambahkan.\n";
}

void tampilDaftarAdmin() {
    vector<DataAdmin> daftar = muatAdmin();
    cout << "\n============= DAFTAR ADMIN =============\n";
    cout << left << setw(5) << "No" << setw(18) << "ID / Username"
         << setw(22) << "Nama Admin" << "Password\n";
    cout << "--------------------------------------------------------\n";
    for (size_t i = 0; i < daftar.size(); i++) {
        cout << left << setw(5) << (i + 1)
             << setw(18) << daftar[i].id_admin
             << setw(22) << daftar[i].nama_admin
             << "********\n";
    }
    cout << "--------------------------------------------------------\n";
}

void kelolaAdmin() {
    int pil;
    do {
        cout << "\n========== KELOLA ADMIN ==========\n";
        cout << "1. Tambah Admin Baru\n";
        cout << "2. Lihat Daftar Admin\n";
        cout << "0. Kembali ke Menu Admin\n";
        pil = bacaInt("Pilih menu: ", 0, 2);

        switch (pil) {
            case 1: tambahAdminBaru(); break;
            case 2: tampilDaftarAdmin(); break;
            case 0: break;
        }
    } while (pil != 0);
}
