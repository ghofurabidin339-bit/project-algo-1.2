// ==================================================
// NAMA FILE : main.cpp
// JENIS     : Program Utama (Main / .cpp)
// ==================================================
#include <iostream>

#include "Util.h"
#include "Admin.h"
#include "Menu.h"
#include "Pelanggan.h"
#include "Meja.h"
#include "Pesanan.h"
#include "Transaksi.h"
#include "Struk.h"

using namespace std;

// POV Pelanggan / Pembeli
static void jalankanMenuPelanggan() {
    int pilihan;
    do {
        cout << "\n=====================================\n";
        cout << "       MENU PELANGGAN - THE BONE\n";
        cout << "=====================================\n";
        cout << "1. Lihat Menu (Barcode Menu)\n";
        cout << "2. Buat Pesanan (Makan di Sini / Bawa Pulang)\n";
        cout << "3. Cek Status Pesanan (Sedang / Sudah Dilayani)\n";
        cout << "0. Kembali ke Menu Awal\n";
        pilihan = bacaInt("Pilih menu: ", 0, 3);

        switch (pilihan) {
            case 1:
                tampilMenuPembeliBarcode();
                break;
            case 2: {
                Pesanan p = buatPesanan();
                if (p.id_pesanan != 0) prosesPembayaran(p);
                break;
            }
            case 3:
                cekStatusPesananPelanggan();
                break;
            case 0:
                cout << "Kembali ke menu awal...\n";
                break;
        }
    } while (pilihan != 0);
}

// POV Admin (Wajib Login ID & Password)
static void jalankanMenuAdmin(const DataAdmin& adminAktif) {
    int pilihan;
    do {
        cout << "\n=============================================\n";
        cout << "     MENU ADMIN - THE BONE (" << adminAktif.nama_admin << ")\n";
        cout << "=============================================\n";
        cout << "1. Kelola Pesanan Masuk (Sedang / Sudah Dilayani & Struk)\n";
        cout << "2. Edit Menu (Tambah / Hapus / Ubah Harga)\n";
        cout << "3. Riwayat Transaksi\n";
        cout << "4. Cetak Struk & Catatan Belanja\n";
        cout << "   (Struk / Catatan Harian / Struk Makanan & Minuman)\n";
        cout << "5. Catat & Lihat Pendapatan\n";
        cout << "6. Manajemen Data Penjualan Otomatis\n";
        cout << "7. Kelola Admin (Tambah / Lihat Admin)\n";
        cout << "8. Lihat Data Pelanggan\n";
        cout << "0. Logout (Kembali ke Menu Awal)\n";
        pilihan = bacaInt("Pilih menu: ", 0, 8);

        switch (pilihan) {
            case 1: menuKelolaPesananAdmin(adminAktif.nama_admin); break;
            case 2: menuEditMenu(); break;
            case 3: tampilRiwayat(); break;
            case 4: menuStrukAdmin(); break;
            case 5: menuPendapatanAdmin(adminAktif.nama_admin); break;
            case 6: manajemenDataPenjualanOtomatis(); break;
            case 7: kelolaAdmin(); break;
            case 8: tampilPelanggan(); break;
            case 0: cout << "Logout berhasil. Kembali ke menu awal.\n"; break;
        }
    } while (pilihan != 0);
}

int main() {
    // Pastikan data awal (menu & akun admin default) siap
    muatMenu();
    muatAdmin();

    int peran;
    do {
        cout << "\n=====================================\n";
        cout << "   THE BONE - APLIKASI KASIR & MENU\n";
        cout << "=====================================\n";
        cout << "Masuk sebagai:\n";
        cout << "1. Pelanggan / Pembeli\n";
        cout << "2. Admin (Wajib Login ID & Password)\n";
        cout << "0. Keluar\n";
        peran = bacaInt("Pilih akses (0-2): ", 0, 2);

        switch (peran) {
            case 1:
                jalankanMenuPelanggan();
                break;
            case 2: {
                DataAdmin adminAktif;
                if (loginAdmin(adminAktif)) {
                    jalankanMenuAdmin(adminAktif);
                }
                break;
            }
            case 0:
                cout << "Terima kasih telah menggunakan aplikasi THE BONE!\n";
                break;
        }
    } while (peran != 0);

    return 0;
}
