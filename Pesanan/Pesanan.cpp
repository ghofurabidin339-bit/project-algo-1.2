// ==================================================
// NAMA FILE : Pesanan.cpp
// JENIS     : Implementasi (.cpp) - Modul Pesanan & Status Pelayanan
// ==================================================
#include "Pesanan.h"
#include "Meja.h"
#include "Menu.h"
#include "Pelanggan.h"
#include "Transaksi.h"
#include "Struk.h"
#include "Util.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

static int idPesananBaru() {
    ifstream file("pesanan.txt");
    string baris;
    int terbesar = 0;
    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.empty()) continue;
        int id = atoi(p[0].c_str());
        if (id > terbesar) terbesar = id;
    }
    return terbesar + 1;
}

static int daftarPelangganLangsung() {
    vector<DataPelanggan> daftar = muatPelanggan();
    DataPelanggan d;
    d.id_pelanggan = 1;
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_pelanggan >= d.id_pelanggan) {
            d.id_pelanggan = daftar[i].id_pelanggan + 1;
        }
    }

    cout << "\n--- Data Pembeli ---\n";
    d.nama_pelanggan = bacaString("Nama pembeli : ");
    d.no_wa          = bacaString("No. WA       : ");

    daftar.push_back(d);
    simpanPelanggan(daftar);
    cout << "Data pembeli tersimpan (ID Pelanggan Anda: " << d.id_pelanggan << ").\n";
    return d.id_pelanggan;
}

vector<StatusPesanan> muatStatusPesanan() {
    vector<StatusPesanan> daftar;
    ifstream file("status_pesanan.txt");
    string baris;

    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.size() < 4) continue;

        StatusPesanan s;
        s.id_pesanan    = atoi(p[0].c_str());
        s.status        = p[1];
        s.waktu_update  = p[2];
        s.diproses_oleh = p[3];
        daftar.push_back(s);
    }
    file.close();
    return daftar;
}

void simpanStatusPesanan(const vector<StatusPesanan>& daftar) {
    ofstream file("status_pesanan.txt");
    for (size_t i = 0; i < daftar.size(); i++) {
        file << daftar[i].id_pesanan << "|"
             << daftar[i].status << "|"
             << daftar[i].waktu_update << "|"
             << daftar[i].diproses_oleh << "\n";
    }
    file.close();
}

string ambilStatusPesanan(int id_pesanan) {
    vector<StatusPesanan> daftar = muatStatusPesanan();
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_pesanan == id_pesanan) {
            return daftar[i].status;
        }
    }
    return "Sedang Dilayani";
}

void setStatusPesanan(int id_pesanan, const string& statusBaru, const string& oleh) {
    vector<StatusPesanan> daftar = muatStatusPesanan();
    string waktu = tanggalSekarang();

    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_pesanan == id_pesanan) {
            daftar[i].status        = statusBaru;
            daftar[i].waktu_update  = waktu;
            daftar[i].diproses_oleh = oleh;
            simpanStatusPesanan(daftar);
            return;
        }
    }

    StatusPesanan baru;
    baru.id_pesanan    = id_pesanan;
    baru.status        = statusBaru;
    baru.waktu_update  = waktu;
    baru.diproses_oleh = oleh;
    daftar.push_back(baru);
    simpanStatusPesanan(daftar);
}

int hitungTotal(const Pesanan& p) {
    int total = 0;
    for (size_t i = 0; i < p.item.size(); i++) {
        total += p.item[i].harga * p.item[i].jumlah;
    }
    return total;
}

void tampilRingkasan(const Pesanan& p) {
    cout << "\n========== RINGKASAN PESANAN ==========\n";
    if (p.id_pesanan > 0) {
        cout << "ID Pesanan : #" << p.id_pesanan << "\n";
        cout << "Status     : [" << ambilStatusPesanan(p.id_pesanan) << "]\n";
    }
    cout << "Layanan    : " << formatLayananMeja(p.layanan) << "\n";
    cout << "---------------------------------------------------------------\n";
    cout << left << setw(20) << "Menu" << setw(10) << "Kategori"
         << setw(6) << "Qty" << setw(14) << "Harga" << "Subtotal\n";
    cout << "---------------------------------------------------------------\n";
    for (size_t i = 0; i < p.item.size(); i++) {
        cout << left << setw(20) << p.item[i].nama_menu
             << setw(10) << p.item[i].kategori
             << setw(6) << p.item[i].jumlah
             << setw(14) << rupiah(p.item[i].harga)
             << rupiah(p.item[i].harga * p.item[i].jumlah) << "\n";
    }
    cout << "---------------------------------------------------------------\n";
    cout << "TOTAL : " << rupiah(hitungTotal(p)) << "\n";
}

Pesanan buatPesanan() {
    Pesanan p;
    p.id_pesanan           = 0;
    p.id_pelanggan         = 0;
    p.layanan.tipe_pesanan = "Bawa Pulang";
    p.layanan.nomor_meja   = 0;

    // 1. Identitas Pembeli
    vector<DataPelanggan> pel = muatPelanggan();
    int idp = 0;

    if (pel.empty()) {
        cout << "\nSelamat datang! Silakan isi data pembeli terlebih dahulu.\n";
        idp = daftarPelangganLangsung();
        pel = muatPelanggan();
    } else {
        cout << "\nApakah Anda sudah punya ID Pelanggan?\n";
        cout << "1. Pembeli Baru (Isi Nama & No. WA)\n";
        cout << "2. Sudah Terdaftar (Masukkan ID Pelanggan)\n";
        cout << "0. Batal\n";
        int modePel = bacaInt("Pilihan (0-2): ", 0, 2);
        if (modePel == 0) return p;

        if (modePel == 1) {
            idp = daftarPelangganLangsung();
            pel = muatPelanggan();
        } else {
            tampilPelanggan();
            idp = bacaInt("Masukkan ID pelanggan (0 = batal): ", 0, 1000000);
            if (idp == 0) return p;
        }
    }

    int idxPel = cariPelanggan(pel, idp);
    if (idxPel == -1) {
        cout << "ID pelanggan tidak ditemukan.\n";
        return p;
    }
    p.id_pelanggan = idp;
    cout << "Pelanggan: " << pel[idxPel].nama_pelanggan << "\n";

    // 2. Pilih Makan di Sini (Meja) atau Bawa Pulang
    p.layanan = pilihLayananMeja();

    // 3. Pilih menu (bisa berkali-kali)
    vector<DataMenu> daftar = muatMenu();
    if (daftar.empty()) {
        cout << "Maaf, daftar menu sedang kosong.\n";
        return p;
    }

    while (true) {
        tampilMenu();
        int idm = bacaInt("Pilih ID menu (0 = selesai): ", 0, 1000000);
        if (idm == 0) break;

        int idx = cariMenu(daftar, idm);
        if (idx == -1) {
            cout << "ID menu tidak ditemukan.\n";
            continue;
        }

        int sudah = 0, posisi = -1;
        for (size_t i = 0; i < p.item.size(); i++) {
            if (p.item[i].id_menu == idm) {
                sudah = p.item[i].jumlah;
                posisi = (int)i;
            }
        }

        int sisa = daftar[idx].stok - sudah;
        if (sisa <= 0) {
            cout << "Maaf, stok menu ini habis.\n";
            continue;
        }

        int jml = bacaInt("Jumlah (maks " + intKeStr(sisa) + ", 0 = batal): ", 0, sisa);
        if (jml == 0) continue;

        if (posisi >= 0) {
            p.item[posisi].jumlah += jml;
        } else {
            ItemPesanan it;
            it.id_menu   = idm;
            it.nama_menu = daftar[idx].nama_menu;
            it.kategori  = daftar[idx].kategori;
            it.harga     = daftar[idx].harga;
            it.jumlah    = jml;
            p.item.push_back(it);
        }
        cout << "Ditambahkan ke keranjang.\n";
    }

    if (p.item.empty()) {
        cout << "Keranjang kosong, pesanan dibatalkan.\n";
        return p;
    }

    // 4. Konfirmasi
    tampilRingkasan(p);
    int ok = bacaInt("Konfirmasi pesanan? (1 = Ya, 2 = Batal): ", 1, 2);
    if (ok == 2) {
        p.item.clear();
        cout << "Pesanan dibatalkan.\n";
        return p;
    }

    // 5. Kurangi stok lalu simpan pesanan
    for (size_t i = 0; i < p.item.size(); i++) {
        int idx = cariMenu(daftar, p.item[i].id_menu);
        if (idx >= 0) daftar[idx].stok -= p.item[i].jumlah;
    }
    simpanMenu(daftar);

    p.id_pesanan = idPesananBaru();
    ofstream file("pesanan.txt", ios::app);
    for (size_t i = 0; i < p.item.size(); i++) {
        file << p.id_pesanan << "|"
             << p.id_pelanggan << "|"
             << p.layanan.tipe_pesanan << "|"
             << p.layanan.nomor_meja << "|"
             << p.item[i].id_menu << "|"
             << p.item[i].jumlah << "|"
             << p.item[i].nama_menu << "|"
             << p.item[i].kategori << "|"
             << p.item[i].harga << "\n";
    }
    file.close();

    // Otomatis set status pesanan menjadi "Sedang Dilayani"
    setStatusPesanan(p.id_pesanan, "Sedang Dilayani", "Pelanggan");

    cout << "Pesanan tersimpan dengan ID #" << p.id_pesanan
         << " | Status: [Sedang Dilayani].\n";
    return p;
}

bool muatPesanan(int id_pesanan, Pesanan& hasil) {
    ifstream file("pesanan.txt");
    vector<DataMenu> daftar = muatMenu();
    string baris;
    bool ketemu = false;

    hasil.id_pesanan           = id_pesanan;
    hasil.id_pelanggan         = 0;
    hasil.layanan.tipe_pesanan = "Bawa Pulang";
    hasil.layanan.nomor_meja   = 0;
    hasil.item.clear();

    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.size() < 4) continue;
        if (atoi(p[0].c_str()) != id_pesanan) continue;

        ketemu = true;
        hasil.id_pelanggan = atoi(p[1].c_str());

        ItemPesanan it;
        if (p.size() >= 9) {
            hasil.layanan.tipe_pesanan = p[2];
            hasil.layanan.nomor_meja   = atoi(p[3].c_str());
            it.id_menu                 = atoi(p[4].c_str());
            it.jumlah                  = atoi(p[5].c_str());
            it.nama_menu               = p[6];
            it.kategori                = p[7];
            it.harga                   = atoi(p[8].c_str());
        } else if (p.size() >= 6) {
            hasil.layanan.tipe_pesanan = p[2];
            hasil.layanan.nomor_meja   = atoi(p[3].c_str());
            it.id_menu                 = atoi(p[4].c_str());
            it.jumlah                  = atoi(p[5].c_str());
            int idx = cariMenu(daftar, it.id_menu);
            it.nama_menu = (idx >= 0) ? daftar[idx].nama_menu : "(menu dihapus)";
            it.kategori  = (idx >= 0) ? daftar[idx].kategori : "Makanan";
            it.harga     = (idx >= 0) ? daftar[idx].harga : 0;
        } else {
            it.id_menu                 = atoi(p[2].c_str());
            it.jumlah                  = atoi(p[3].c_str());
            int idx = cariMenu(daftar, it.id_menu);
            it.nama_menu = (idx >= 0) ? daftar[idx].nama_menu : "(menu dihapus)";
            it.kategori  = (idx >= 0) ? daftar[idx].kategori : "Makanan";
            it.harga     = (idx >= 0) ? daftar[idx].harga : 0;
        }

        hasil.item.push_back(it);
    }
    return ketemu;
}

vector<Pesanan> muatSemuaPesanan() {
    vector<Pesanan> semua;
    ifstream file("pesanan.txt");
    vector<DataMenu> daftar = muatMenu();
    string baris;

    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.size() < 4) continue;

        int idp = atoi(p[0].c_str());
        int pos = -1;
        for (size_t i = 0; i < semua.size(); i++) {
            if (semua[i].id_pesanan == idp) { pos = (int)i; break; }
        }
        if (pos == -1) {
            Pesanan baru;
            baru.id_pesanan           = idp;
            baru.id_pelanggan         = atoi(p[1].c_str());
            baru.layanan.tipe_pesanan = (p.size() >= 6) ? p[2] : "Bawa Pulang";
            baru.layanan.nomor_meja   = (p.size() >= 6) ? atoi(p[3].c_str()) : 0;
            semua.push_back(baru);
            pos = (int)semua.size() - 1;
        }

        ItemPesanan it;
        if (p.size() >= 9) {
            it.id_menu   = atoi(p[4].c_str());
            it.jumlah    = atoi(p[5].c_str());
            it.nama_menu = p[6];
            it.kategori  = p[7];
            it.harga     = atoi(p[8].c_str());
        } else if (p.size() >= 6) {
            it.id_menu   = atoi(p[4].c_str());
            it.jumlah    = atoi(p[5].c_str());
            int idx = cariMenu(daftar, it.id_menu);
            it.nama_menu = (idx >= 0) ? daftar[idx].nama_menu : "(menu dihapus)";
            it.kategori  = (idx >= 0) ? daftar[idx].kategori : "Makanan";
            it.harga     = (idx >= 0) ? daftar[idx].harga : 0;
        } else {
            it.id_menu   = atoi(p[2].c_str());
            it.jumlah    = atoi(p[3].c_str());
            int idx = cariMenu(daftar, it.id_menu);
            it.nama_menu = (idx >= 0) ? daftar[idx].nama_menu : "(menu dihapus)";
            it.kategori  = (idx >= 0) ? daftar[idx].kategori : "Makanan";
            it.harga     = (idx >= 0) ? daftar[idx].harga : 0;
        }
        semua[pos].item.push_back(it);
    }
    return semua;
}

// POV Pelanggan: melihat status pesanan real-time (terhubung dengan update Admin)
void cekStatusPesananPelanggan() {
    vector<Pesanan> semua = muatSemuaPesanan();
    if (semua.empty()) {
        cout << "\nBelum ada pesanan yang tercatat.\n";
        return;
    }

    cout << "\n========= CEK STATUS PESANAN SAYA =========\n";
    cout << "1. Cari berdasarkan ID Pesanan\n";
    cout << "2. Cari berdasarkan ID Pelanggan\n";
    cout << "0. Kembali\n";
    int pil = bacaInt("Pilihan (0-2): ", 0, 2);
    if (pil == 0) return;

    vector<DataPelanggan> pel = muatPelanggan();
    vector<StatusPesanan> daftarStatus = muatStatusPesanan();

    if (pil == 1) {
        int idCari = bacaInt("Masukkan ID Pesanan: ", 1, 1000000);
        Pesanan p;
        if (!muatPesanan(idCari, p)) {
            cout << "Pesanan #" << idCari << " tidak ditemukan.\n";
            return;
        }
        int idxPel = cariPelanggan(pel, p.id_pelanggan);
        string namaPel = (idxPel >= 0) ? pel[idxPel].nama_pelanggan : "-";
        string status = ambilStatusPesanan(idCari);
        string waktuUpd = "-";
        for (size_t i = 0; i < daftarStatus.size(); i++) {
            if (daftarStatus[i].id_pesanan == idCari) {
                waktuUpd = daftarStatus[i].waktu_update;
                break;
            }
        }

        cout << "\n-----------------------------------------------------\n";
        cout << "ID Pesanan   : #" << p.id_pesanan << "\n";
        cout << "Pelanggan    : " << namaPel << " (ID " << p.id_pelanggan << ")\n";
        cout << "Layanan      : " << formatLayananMeja(p.layanan) << "\n";
        cout << "Status       : [" << status << "]\n";
        cout << "Update Akhir : " << waktuUpd << "\n";
        tampilRingkasan(p);
    } else {
        int idPelCari = bacaInt("Masukkan ID Pelanggan Anda: ", 1, 1000000);
        int idxPel = cariPelanggan(pel, idPelCari);
        if (idxPel == -1) {
            cout << "ID Pelanggan tidak ditemukan.\n";
            return;
        }

        cout << "\n===== DAFTAR PESANAN: " << pel[idxPel].nama_pelanggan << " =====\n";
        cout << left << setw(10) << "ID Psn" << setw(26) << "Layanan"
             << setw(14) << "Total" << "Status\n";
        cout << "--------------------------------------------------------------------\n";
        bool ada = false;
        for (size_t i = 0; i < semua.size(); i++) {
            if (semua[i].id_pelanggan == idPelCari) {
                ada = true;
                cout << left << setw(10) << ("#" + intKeStr(semua[i].id_pesanan))
                     << setw(26) << formatLayananMeja(semua[i].layanan)
                     << setw(14) << rupiah(hitungTotal(semua[i]))
                     << "[" << ambilStatusPesanan(semua[i].id_pesanan) << "]\n";
            }
        }
        if (!ada) cout << "(Belum ada pesanan atas ID pelanggan tersebut)\n";
        cout << "--------------------------------------------------------------------\n";
    }
}

// POV Admin: menampilkan daftar pesanan masuk dengan filter status
void tampilDaftarPesananAdmin(const string& filterStatus) {
    vector<Pesanan> semua = muatSemuaPesanan();
    vector<DataPelanggan> pel = muatPelanggan();

    int jmlSedang = 0, jmlSudah = 0;
    for (size_t i = 0; i < semua.size(); i++) {
        if (ambilStatusPesanan(semua[i].id_pesanan) == "Sudah Dilayani") jmlSudah++;
        else jmlSedang++;
    }

    string judul = "SEMUA PESANAN MASUK";
    if (filterStatus == "Sedang Dilayani") judul = "PESANAN SEDANG DILAYANI";
    else if (filterStatus == "Sudah Dilayani") judul = "PESANAN SUDAH DILAYANI";

    cout << "\n===============================================================================\n";
    cout << "  " << judul << "  (Sedang Dilayani: " << jmlSedang
         << " | Sudah Dilayani: " << jmlSudah << ")\n";
    cout << "===============================================================================\n";

    if (semua.empty()) {
        cout << "(Belum ada pesanan masuk)\n";
        cout << "===============================================================================\n";
        return;
    }

    cout << left << setw(8) << "ID Psn" << setw(16) << "Pelanggan"
         << setw(24) << "Layanan" << setw(13) << "Total" << "Status\n";
    cout << "-------------------------------------------------------------------------------\n";

    bool ada = false;
    for (size_t i = 0; i < semua.size(); i++) {
        string st = ambilStatusPesanan(semua[i].id_pesanan);
        if (!filterStatus.empty() && st != filterStatus) continue;

        ada = true;
        int idxPel = cariPelanggan(pel, semua[i].id_pelanggan);
        string namaPel = (idxPel >= 0) ? pel[idxPel].nama_pelanggan : "-";
        cout << left << setw(8) << ("#" + intKeStr(semua[i].id_pesanan))
             << setw(16) << namaPel.substr(0, 15)
             << setw(24) << formatLayananMeja(semua[i].layanan).substr(0, 23)
             << setw(13) << rupiah(hitungTotal(semua[i]))
             << "[" << st << "]\n";
    }
    if (!ada) {
        cout << "(Tidak ada pesanan dengan status '" << filterStatus << "')\n";
    }
    cout << "-------------------------------------------------------------------------------\n";
}

// POV Admin: sub-menu kelola pesanan, ubah status, & cetak struk langsung
void menuKelolaPesananAdmin(const string& namaAdmin) {
    int pil;
    do {
        cout << "\n=========== KELOLA PESANAN MASUK (ADMIN) ===========\n";
        cout << "1. Lihat Semua Pesanan & Status\n";
        cout << "2. Lihat Pesanan Sedang Dilayani\n";
        cout << "3. Lihat Pesanan Sudah Dilayani\n";
        cout << "4. Ubah Status Pesanan (Sedang <-> Sudah Dilayani)\n";
        cout << "5. Lihat Detail Pesanan & Cetak Struk\n";
        cout << "0. Kembali ke Menu Admin\n";
        pil = bacaInt("Pilih menu: ", 0, 5);

        switch (pil) {
            case 1:
                tampilDaftarPesananAdmin("");
                break;
            case 2:
                tampilDaftarPesananAdmin("Sedang Dilayani");
                break;
            case 3:
                tampilDaftarPesananAdmin("Sudah Dilayani");
                break;
            case 4: {
                tampilDaftarPesananAdmin("");
                vector<Pesanan> semua = muatSemuaPesanan();
                if (semua.empty()) break;

                int id = bacaInt("Masukkan ID Pesanan yang ingin diubah statusnya (0 = batal): ", 0, 1000000);
                if (id == 0) break;

                Pesanan p;
                if (!muatPesanan(id, p)) {
                    cout << "ID Pesanan #" << id << " tidak ditemukan.\n";
                    break;
                }

                string stLama = ambilStatusPesanan(id);
                cout << "Status saat ini untuk Pesanan #" << id << ": [" << stLama << "]\n";
                cout << "Ubah status menjadi:\n";
                cout << "1. Sedang Dilayani\n";
                cout << "2. Sudah Dilayani\n";
                cout << "0. Batal\n";
                int stPil = bacaInt("Pilihan (0-2): ", 0, 2);
                if (stPil == 1) {
                    setStatusPesanan(id, "Sedang Dilayani", namaAdmin);
                    cout << "Pesanan #" << id << " berhasil diubah ke [Sedang Dilayani].\n";
                } else if (stPil == 2) {
                    setStatusPesanan(id, "Sudah Dilayani", namaAdmin);
                    cout << "Pesanan #" << id << " berhasil ditandai [Sudah Dilayani].\n";
                }
                break;
            }
            case 5: {
                tampilDaftarPesananAdmin("");
                vector<Pesanan> semua = muatSemuaPesanan();
                if (semua.empty()) break;

                int id = bacaInt("Masukkan ID Pesanan untuk lihat detail / cetak struk (0 = batal): ", 0, 1000000);
                if (id == 0) break;

                Pesanan p;
                if (!muatPesanan(id, p)) {
                    cout << "ID Pesanan #" << id << " tidak ditemukan.\n";
                    break;
                }

                tampilRingkasan(p);
                DataTransaksi t;
                if (cariTransaksiByPesanan(id, t)) {
                    int cetak = bacaInt("Cetak struk untuk pesanan ini? (1 = Konsol & Web, 2 = Konsol saja, 0 = Tidak): ", 0, 2);
                    if (cetak == 1) {
                        cetakStrukKonsol(t);
                        cetakStrukWeb(t);
                    } else if (cetak == 2) {
                        cetakStrukKonsol(t);
                    }
                } else {
                    cout << "(Pesanan ini belum memiliki catatan transaksi pembayaran)\n";
                }
                break;
            }
            case 0:
                break;
        }
    } while (pil != 0);
}
