



#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <climits>
#include <cctype>
#include <cstdlib>
using namespace std;


















string formatRupiah(long nilai) {
    string s = to_string(nilai), hasil = "";
    int hitung = 0;
    for (int i = s.size() - 1; i >= 0; i--) {
        hasil = s[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i > 0) hasil = "." + hasil;
    }
    return "Rp " + hasil;
}






int bacaAngka(string pesan, int batasBawah, int batasAtas) {
    while (true) {
        cout << pesan;
        string baris;
        getline(cin, baris);
        bool valid = !baris.empty() && baris.size() <= 9;
        for (int i = 0; i < baris.size(); i++)
            if (!isdigit(baris[i])) valid = false;
        if (valid) {
            int nilai = stoi(baris);
            if (nilai >= batasBawah && nilai <= batasAtas) return nilai;
        }
        cout << "Input tidak valid! Masukkan angka " << batasBawah
             << " - " << batasAtas << endl;
    }
}


















struct Paket {
    int id;
    string nama;
    string kategori;
    long biaya;
};

vector<Paket> daftarPaket;

void tampilHeader() {
    cout << left << setw(6) << "ID" << setw(32) << "Nama Barang"
         << setw(12) << "Kategori" << right << setw(14) << "Biaya Dasar" << endl;
    garis();
}

void tampilPaket(const Paket& p) {
    cout << left << setw(6) << p.id << setw(32) << p.nama
         << setw(12) << p.kategori << right << setw(14) << formatRupiah(p.biaya) << endl;
}

void tampilDaftar(const vector<Paket>& daftar) {
    tampilHeader();
    for (int i = 0; i < daftar.size(); i++) tampilPaket(daftar[i]);
    cout << "Total: " << daftar.size() << " paket" << endl;
}


typedef bool (*Pembanding)(const Paket&, const Paket&);

void merge(vector<Paket>& a, int l, int m, int r, Pembanding sebelum) {
    vector<Paket> kiri(a.begin() + l, a.begin() + m + 1);
    vector<Paket> kanan(a.begin() + m + 1, a.begin() + r + 1);
    int i = 0, j = 0, k = l;

    while (i < kiri.size() && j < kanan.size()) {
        if (sebelum(kanan[j], kiri[i])) a[k++] = kanan[j++];
        else a[k++] = kiri[i++];
    }
    while (i < kiri.size()) a[k++] = kiri[i++];
    while (j < kanan.size()) a[k++] = kanan[j++];
}

void mergeSort(vector<Paket>& a, int l, int r, Pembanding sebelum) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m, sebelum);
    mergeSort(a, m + 1, r, sebelum);
    merge(a, l, m, r, sebelum);
}

bool urutKategori(const Paket& a, const Paket& b) {
    if (a.kategori != b.kategori) return a.kategori < b.kategori;
    if (a.biaya != b.biaya) return a.biaya < b.biaya;
    return a.id < b.id;
}

bool urutBiayaNaik(const Paket& a, const Paket& b) {
    if (a.biaya != b.biaya) return a.biaya < b.biaya;
    return a.id < b.id;
}

bool urutBiayaTurun(const Paket& a, const Paket& b) {
    if (a.biaya != b.biaya) return a.biaya > b.biaya;
    return a.id < b.id;
}

void menuUrutkan() {
    cout << "=== URUTKAN DAFTAR PAKET (Merge Sort) ===" << endl;
    cout << "1. Berdasarkan Kategori (A-Z), lalu biaya termurah" << endl;
    cout << "2. Berdasarkan Biaya (termurah ke termahal)" << endl;
    cout << "3. Berdasarkan Biaya (termahal ke termurah)" << endl;
    cout << "0. Kembali" << endl;
    int pilih = bacaAngka("Pilih: ", 0, 3);
    if (pilih == 0) return;

    vector<Paket> salinan = daftarPaket;
    if (pilih == 1) mergeSort(salinan, 0, salinan.size() - 1, urutKategori);
    else if (pilih == 2) mergeSort(salinan, 0, salinan.size() - 1, urutBiayaNaik);
    else mergeSort(salinan, 0, salinan.size() - 1, urutBiayaTurun);

    cout << endl;
    tampilDaftar(salinan);
}


















































































































































































































































































































































































































































































































































































































































































int main() {
    isiData();

    int pilih;
    do {
        bersihkanLayar();
        cout << "==============================================================" << endl;
        cout << "       FASTTRACK LOGISTICS - Sistem Logistik & Ekspedisi" << endl;
        cout << "==============================================================" << endl;
        cout << "1. Urutkan Daftar Paket (Sorting)" << endl;
        cout << "2. Cari Paket berdasarkan ID / No. Resi (Hash)" << endl;
        cout << "3. Cari Paket berdasarkan Nama / Kategori / Biaya (Searching)" << endl;
        cout << "4. Manifest Kurir & Riwayat Transaksi (Array & Hash)" << endl;
        cout << "5. Penelusuran Jaringan Cabang (BFS & DFS)" << endl;
        cout << "6. Rute Terpendek & Ongkos Kirim (Dijkstra)" << endl;
        cout << "7. Jalur Distribusi Utama (Minimum Spanning Tree)" << endl;
        cout << "0. Keluar" << endl;
        pilih = bacaAngka("Pilih menu: ", 0, 7);
        cout << endl;

        switch (pilih) {
            case 1: menuUrutkan(); break;
            case 2: menuCariId(); break;
            case 3: menuSearching(); break;
            case 4: menuManifest(); break;
            case 5: menuTraversal(); break;
            case 6: menuRuteTerpendek(); break;
            case 7: menuMST(); break;
            case 0: cout << "Terima kasih telah menggunakan FastTrack Logistics." << endl; break;
        }
        if (pilih >= 1 && pilih <= 3) tekanEnter();
        if (pilih >= 5 && pilih <= 7) tekanEnter();
    } while (pilih != 0);

    return 0;
}









