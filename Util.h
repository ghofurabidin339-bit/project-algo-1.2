// ==================================================
// NAMA FILE : Util.h
// JENIS     : Header (.h) - Fungsi Bantu Umum
// ==================================================
#ifndef UTIL_H
#define UTIL_H

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <ctime>
#include <cstdlib>
#include <cctype>

using namespace std;

inline string intKeStr(int n) {
    ostringstream os;
    os << n;
    return os.str();
}

// Hapus karakter '\r' di akhir baris (antisipasi file Windows CRLF)
inline string hapusCR(string s) {
    if (!s.empty() && s[s.size() - 1] == '\r') {
        s.erase(s.size() - 1);
    }
    return s;
}

// Ubah string ke huruf kecil
inline string keHurufKecil(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        s[i] = (char)tolower((unsigned char)s[i]);
    }
    return s;
}

// Memecah satu baris file berdasarkan pemisah '|'
inline vector<string> pisah(const string& baris, char pemisah = '|') {
    vector<string> hasil;
    string bagian;
    istringstream iss(hapusCR(baris));
    while (getline(iss, bagian, pemisah)) {
        hasil.push_back(bagian);
    }
    return hasil;
}

// Mengganti karakter '|' pada input supaya format file tidak rusak
inline string bersihkan(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '|') s[i] = ' ';
    }
    return s;
}

// 25000 -> "Rp 25.000"
inline string rupiah(int n) {
    string angka = intKeStr(n < 0 ? -n : n);
    string hasil;
    int hitung = 0;
    for (int i = (int)angka.size() - 1; i >= 0; i--) {
        hasil = angka[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i != 0) hasil = "." + hasil;
    }
    return string(n < 0 ? "-Rp " : "Rp ") + hasil;
}

inline string tanggalSekarang() {
    time_t t = time(0);
    tm* l = localtime(&t);
    char buf[32];
    strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M", l);
    return string(buf);
}

inline string tanggalHariIni() {
    time_t t = time(0);
    tm* l = localtime(&t);
    char buf[16];
    strftime(buf, sizeof(buf), "%d-%m-%Y", l);
    return string(buf);
}

// Baca angka dengan validasi (tidak error kalau user ngetik huruf)
inline int bacaInt(const string& label, int minV, int maxV) {
    int x;
    while (true) {
        cout << label;
        if (cin >> x && x >= minV && x <= maxV) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input tidak valid, coba lagi.\n";
    }
}

inline string bacaString(const string& label) {
    string s;
    do {
        cout << label;
        if (!getline(cin, s)) exit(0);
        s = hapusCR(s);
    } while (s.empty());
    return bersihkan(s);
}

// Membaca string yang boleh kosong (misal tekan Enter untuk tanggal hari ini)
inline string bacaStringOpsional(const string& label) {
    string s;
    cout << label;
    if (!getline(cin, s)) exit(0);
    return bersihkan(hapusCR(s));
}

// Supaya teks aman ditampilkan di HTML
inline string escapeHtml(const string& s) {
    string h;
    for (size_t i = 0; i < s.size(); i++) {
        switch (s[i]) {
            case '&':  h += "&amp;";  break;
            case '<':  h += "&lt;";   break;
            case '>':  h += "&gt;";   break;
            case '"':  h += "&quot;"; break;
            case '\'': h += "&#39;";  break;
            default:   h += s[i];
        }
    }
    return h;
}

#endif
