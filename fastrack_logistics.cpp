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

void bersihkanLayar() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void tekanEnter() {
    cout << "\nTekan Enter untuk lanjut...";
    string s;
    getline(cin, s);
}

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

string keHurufKecil(string s) {
    for (int i = 0; i < s.size(); i++) s[i] = tolower(s[i]);
    return s;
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

string bacaTeks(string pesan) {
    cout << pesan;
    string baris;
    getline(cin, baris);
    return baris;
}

void garis() {
    cout << string(78, '-') << endl;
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

template <typename T>
class HashTable {
private:
    int ukuran;
    vector<int> kunci;
    vector<T> nilai;
    int jumlahData;

    int hash1(int key) {
        return key % ukuran;
    }

    int hash2(int key) {
        return 7 - (key % 7);
    }

public:
    int percobaanTerakhir;

    HashTable(int n) {
        ukuran = n;
        kunci.assign(n, -1);
        nilai.resize(n);
        jumlahData = 0;
        percobaanTerakhir = 0;
    }

    bool insert(int key, const T& value) {
        int index = hash1(key);
        int step = hash2(key);
        int indexAwal = index;

        while (kunci[index] != -1) {
            if (kunci[index] == key) {
                nilai[index] = value;
                return true;
            }
            index = (index + step) % ukuran;
            if (index == indexAwal) {
                cout << "Tabel penuh. Tidak dapat menambahkan data." << endl;
                return false;
            }
        }
        kunci[index] = key;
        nilai[index] = value;
        jumlahData++;
        return true;
    }

    T* search(int key) {
        int index = hash1(key);
        int step = hash2(key);
        int indexAwal = index;
        percobaanTerakhir = 0;

        while (kunci[index] != -1) {
            percobaanTerakhir++;
            if (kunci[index] == key) return &nilai[index];
            index = (index + step) % ukuran;
            if (index == indexAwal) return NULL;
        }
        return NULL;
    }

    int indexAwal(int key) {
        return hash1(key);
    }

    int banyakData() {
        return jumlahData;
    }
};

extern HashTable<Paket> hashPaket;

void menuCariId() {
    cout << "=== CARI PAKET BERDASARKAN ID (Hash Table) ===" << endl;
    int id = bacaAngka("Masukkan ID Paket: ", 0, 999999);

    Paket* p = hashPaket.search(id);
    cout << "Hash1(" << id << ") = " << hashPaket.indexAwal(id)
         << ", jumlah probe = " << hashPaket.percobaanTerakhir << endl;

    if (p == NULL) {
        cout << "Paket dengan ID " << id << " tidak ditemukan!" << endl;
        return;
    }
    cout << "\nPaket ditemukan:" << endl;
    cout << "ID          : " << p->id << endl;
    cout << "Nama Barang : " << p->nama << endl;
    cout << "Kategori    : " << p->kategori << endl;
    cout << "Biaya Dasar : " << formatRupiah(p->biaya) << endl;
}

vector<Paket> linearSearch(const vector<Paket>& daftar, string kata, bool cariKategori) {
    vector<Paket> hasil;
    int pengecekan = 0;
    kata = keHurufKecil(kata);

    for (int i = 0; i < daftar.size(); i++) {
        pengecekan++;
        string teks = cariKategori ? daftar[i].kategori : daftar[i].nama;
        if (keHurufKecil(teks).find(kata) != string::npos) {
            hasil.push_back(daftar[i]);
        }
    }
    cout << "(Linear Search: " << pengecekan << " data diperiksa)" << endl;
    return hasil;
}

int batasBawah(vector<Paket>& arr, long target) {
    int left = 0, right = arr.size();
    int iterasi = 0;
    while (left < right) {
        iterasi++;
        int middle = left + (right - left) / 2;
        cout << "  Iterasi " << iterasi << ": Left=" << left << ", Right=" << right
             << ", Middle=" << middle << ", Biaya[" << middle << "]=" << arr[middle].biaya << endl;
        if (arr[middle].biaya < target) left = middle + 1;
        else right = middle;
    }
    return left;
}

int batasAtas(vector<Paket>& arr, long target) {
    int left = 0, right = arr.size();
    int iterasi = 0;
    while (left < right) {
        iterasi++;
        int middle = left + (right - left) / 2;
        cout << "  Iterasi " << iterasi << ": Left=" << left << ", Right=" << right
             << ", Middle=" << middle << ", Biaya[" << middle << "]=" << arr[middle].biaya << endl;
        if (arr[middle].biaya <= target) left = middle + 1;
        else right = middle;
    }
    return left;
}

void menuSearching() {
    cout << "=== CARI PAKET (Searching) ===" << endl;
    cout << "1. Berdasarkan Nama Barang (Linear Search)" << endl;
    cout << "2. Berdasarkan Kategori (Linear Search)" << endl;
    cout << "3. Berdasarkan Rentang Biaya (Binary Search)" << endl;
    cout << "0. Kembali" << endl;
    int pilih = bacaAngka("Pilih: ", 0, 3);
    if (pilih == 0) return;

    vector<Paket> hasil;
    if (pilih == 1 || pilih == 2) {
        string kata = bacaTeks(pilih == 1 ? "Masukkan nama barang: " : "Masukkan kategori: ");
        if (kata.empty()) {
            cout << "Kata kunci tidak boleh kosong!" << endl;
            return;
        }
        cout << endl;
        hasil = linearSearch(daftarPaket, kata, pilih == 2);
    } else {
        int minimum = bacaAngka("Biaya minimum (Rp): ", 0, 100000000);
        int maksimum = bacaAngka("Biaya maksimum (Rp): ", minimum, 100000000);

        vector<Paket> terurut = daftarPaket;
        mergeSort(terurut, 0, terurut.size() - 1, urutBiayaNaik);

        cout << "\nMencari batas bawah (biaya >= " << minimum << "):" << endl;
        int awal = batasBawah(terurut, minimum);
        cout << "Mencari batas atas (biaya > " << maksimum << "):" << endl;
        int akhir = batasAtas(terurut, maksimum);

        for (int i = awal; i < akhir; i++) hasil.push_back(terurut[i]);
        cout << endl;
    }

    if (hasil.empty()) cout << "Tidak ada paket yang cocok." << endl;
    else tampilDaftar(hasil);
}

const int MAKS_MANIFEST = 20;
Paket manifest[MAKS_MANIFEST];
int jumlahManifest = 0;

struct Transaksi {
    int id;
    string waktu;
    int tujuan;
    int jarak;
    vector<Paket> isi;
    long biayaPaket;
    long ongkir;
    long total;
};

HashTable<Paket> hashPaket(31);
HashTable<int> paketTerkirim(31);
HashTable<Transaksi> hashTransaksi(53);
vector<int> daftarIdTransaksi;
int idTransaksiBerikut = 1001;

void tampilManifest() {
    if (jumlahManifest == 0) {
        cout << "Manifest kosong!" << endl;
        return;
    }
    tampilHeader();
    long total = 0;
    for (int i = 0; i < jumlahManifest; i++) {
        tampilPaket(manifest[i]);
        total += manifest[i].biaya;
    }
    garis();
    cout << "Jumlah paket: " << jumlahManifest << " | Total biaya dasar: " << formatRupiah(total) << endl;
}

void tambahKeManifest() {
    int id = bacaAngka("Masukkan ID Paket yang akan dimuat: ", 0, 999999);
    Paket* p = hashPaket.search(id);
    if (p == NULL) {
        cout << "ID paket tidak ditemukan!" << endl;
        return;
    }
    int* transaksiLama = paketTerkirim.search(id);
    if (transaksiLama != NULL) {
        cout << "Paket sudah dikirim pada transaksi " << *transaksiLama << "!" << endl;
        return;
    }
    for (int i = 0; i < jumlahManifest; i++) {
        if (manifest[i].id == id) {
            cout << "Paket sudah ada di manifest!" << endl;
            return;
        }
    }
    if (jumlahManifest == MAKS_MANIFEST) {
        cout << "Manifest penuh!" << endl;
        return;
    }
    manifest[jumlahManifest] = *p;
    jumlahManifest++;
    cout << "Paket \"" << p->nama << "\" berhasil ditambahkan ke manifest." << endl;
}

void hapusDariManifest() {
    if (jumlahManifest == 0) {
        cout << "Manifest kosong!" << endl;
        return;
    }
    int id = bacaAngka("Masukkan ID Paket yang akan dihapus: ", 0, 999999);
    for (int i = 0; i < jumlahManifest; i++) {
        if (manifest[i].id == id) {
            for (int j = i; j < jumlahManifest - 1; j++) {
                manifest[j] = manifest[j + 1];
            }
            jumlahManifest--;
            cout << "Paket ID " << id << " berhasil dihapus dari manifest." << endl;
            return;
        }
    }
    cout << "Paket tidak ada di manifest!" << endl;
}

string waktuSekarang() {
    time_t t = time(NULL);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&t));
    return string(buf);
}

const long TARIF_PER_KM = 4000;
void prosesPengiriman(); 
string namaTitik(int i);

void lihatRiwayat() {
    if (daftarIdTransaksi.empty()) {
        cout << "Belum ada riwayat transaksi." << endl;
        return;
    }
    cout << "ID Transaksi tersedia: ";
    for (int i = 0; i < daftarIdTransaksi.size(); i++) cout << daftarIdTransaksi[i] << " ";
    cout << endl;

    int id = bacaAngka("Masukkan ID Transaksi: ", 0, 999999);
    Transaksi* t = hashTransaksi.search(id);
    if (t == NULL) {
        cout << "ID Transaksi tidak ditemukan!" << endl;
        return;
    }
    cout << "\nID Transaksi : " << t->id << endl;
    cout << "Waktu        : " << t->waktu << endl;
    cout << "Tujuan       : " << namaTitik(t->tujuan) << " (" << t->jarak << " km)" << endl << endl;
    tampilDaftar(t->isi);
    cout << "Biaya paket  : " << formatRupiah(t->biayaPaket) << endl;
    cout << "Ongkos kirim : " << formatRupiah(t->ongkir) << " (" << t->jarak << " km x "
         << formatRupiah(TARIF_PER_KM) << ")" << endl;
    cout << "TOTAL        : " << formatRupiah(t->total) << endl;
}

void menuManifest() {
    int pilih;
    do {
        bersihkanLayar();
        cout << "=== MANIFEST KURIR & RIWAYAT TRANSAKSI ===" << endl;
        cout << "1. Lihat manifest" << endl;
        cout << "2. Tambah paket ke manifest" << endl;
        cout << "3. Hapus paket dari manifest" << endl;
        cout << "4. Proses pengiriman" << endl;
        cout << "5. Lihat riwayat (berdasarkan ID Transaksi)" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaAngka("Pilih: ", 0, 5);
        cout << endl;

        if (pilih == 1) tampilManifest();
        else if (pilih == 2) tambahKeManifest();
        else if (pilih == 3) hapusDariManifest();
        else if (pilih == 4) prosesPengiriman();
        else if (pilih == 5) lihatRiwayat();

        if (pilih != 0) tekanEnter();
    } while (pilih != 0);
}

typedef pair<int, int> iPair;

struct Edge {
    int from;
    int to;
    int weight;
};

class DisjointSet {
private:
    vector<int> parent;

public:
    DisjointSet(int n) {
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int v) {
        if (parent[v] != v) parent[v] = find(parent[v]);
        return parent[v];
    }

    bool unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;
        parent[ra] = rb;
        return true;
    }
};

class Graph {
private:
    int V;
    vector<vector<iPair>> adj;

    void dfsRekursif(int u, vector<bool>& visited, vector<int>& urutan) {
        visited[u] = true;
        urutan.push_back(u);

        vector<iPair> tetangga = adj[u];
        sort(tetangga.begin(), tetangga.end());
        for (int i = 0; i < tetangga.size(); i++) {
            int v = tetangga[i].first;
            if (!visited[v]) dfsRekursif(v, visited, urutan);
        }
    }

public:
    Graph(int jumlah) {
        V = jumlah;
        adj.resize(V);
    }

    int jumlahTitik() { return V; }

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<int> bfs(int start) {
        vector<bool> visited(V, false);
        vector<int> urutan;
        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            urutan.push_back(u);

            vector<iPair> tetangga;
            for (int i = 0; i < adj[u].size(); i++)
                tetangga.push_back({adj[u][i].second, adj[u][i].first});
            sort(tetangga.begin(), tetangga.end());

            for (int i = 0; i < tetangga.size(); i++) {
                int v = tetangga[i].second;
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        return urutan;
    }

    vector<int> dfs(int start) {
        vector<bool> visited(V, false);
        vector<int> urutan;
        dfsRekursif(start, visited, urutan);
        return urutan;
    }

   
    void dijkstra(int src, vector<int>& dist, vector<int>& parent) {
        dist.assign(V, INT_MAX);
        parent.assign(V, -1);
        priority_queue<iPair, vector<iPair>, greater<iPair>> pq;

        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
            int u = pq.top().second;
            int d = pq.top().first;
            pq.pop();

            if (d > dist[u]) continue;

            for (int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                int w = adj[u][i].second;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
    }

   
    vector<Edge> kruskal(int& totalBobot) {
        vector<Edge> edges, mst;
        for (int u = 0; u < V; u++)
            for (int i = 0; i < adj[u].size(); i++)
                if (u < adj[u][i].first)
                    edges.push_back({u, adj[u][i].first, adj[u][i].second});

        sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
            return a.weight < b.weight;
        });

        DisjointSet sets(V);
        totalBobot = 0;
        for (int i = 0; i < edges.size(); i++) {
            if (sets.unite(edges[i].from, edges[i].to)) {
                mst.push_back(edges[i]);
                totalBobot += edges[i].weight;
                if (mst.size() == V - 1) break;
            }
        }
        return mst;
    }
};

Graph jaringan(10);

void cetakUrutan(const vector<int>& urutan) {
    for (int i = 0; i < urutan.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << urutan[i];
    }
    cout << endl;
}

void menuTraversal() {
    cout << "=== PENELUSURAN JARINGAN CABANG ===" << endl;
    cout << "\nBFS dari Gudang Pusat (jangkauan terdekat lebih dulu):" << endl;
    cetakUrutan(jaringan.bfs(0));
    cout << "\nDFS dari Gudang Pusat (penelusuran jalur mendalam):" << endl;
    cetakUrutan(jaringan.dfs(0));
}

string namaTitik(int i) {
    if (i == 0) return "Gudang Pusat (Titik 0)";
    return "Cabang Titik " + to_string(i);
}

string teksRute(const vector<int>& parent, int tujuan) {
    vector<int> jalur;
    for (int v = tujuan; v != -1; v = parent[v]) jalur.insert(jalur.begin(), v);
    string s = "";
    for (int i = 0; i < jalur.size(); i++) {
        if (i > 0) s += " -> ";
        s += to_string(jalur[i]);
    }
    return s;
}

void prosesPengiriman() {
    if (jumlahManifest == 0) {
        cout << "Manifest kosong, tidak ada yang bisa diproses!" << endl;
        return;
    }
    int tujuan = bacaAngka("Pilih titik tujuan (1-9): ", 1, 9);

    vector<int> dist, parent;
    jaringan.dijkstra(0, dist, parent);

    Transaksi t;
    t.id = idTransaksiBerikut;
    t.waktu = waktuSekarang();
    t.tujuan = tujuan;
    t.jarak = dist[tujuan];
    t.biayaPaket = 0;
    for (int i = 0; i < jumlahManifest; i++) {
        t.isi.push_back(manifest[i]);
        t.biayaPaket += manifest[i].biaya;
    }
    t.ongkir = (long)t.jarak * TARIF_PER_KM;
    t.total = t.biayaPaket + t.ongkir;

    if (!hashTransaksi.insert(t.id, t)) return;
    idTransaksiBerikut++;
    daftarIdTransaksi.push_back(t.id);
    for (int i = 0; i < jumlahManifest; i++) paketTerkirim.insert(manifest[i].id, t.id);
    jumlahManifest = 0;

    cout << "\nPengiriman berhasil diproses!" << endl;
    cout << "ID Transaksi : " << t.id << endl;
    cout << "Tujuan       : " << namaTitik(tujuan) << endl;
    cout << "Total Bayar  : " << formatRupiah(t.total) << endl;
}

void menuRuteTerpendek() {
    cout << "=== RUTE TERPENDEK & ONGKOS KIRIM (Dijkstra) ===" << endl;
    cout << "Tarif: " << formatRupiah(TARIF_PER_KM) << " / km" << endl << endl;

    vector<int> dist, parent;
    jaringan.dijkstra(0, dist, parent);

    cout << left << setw(8) << "Titik" << setw(10) << "Jarak" << setw(16) << "Ongkir" << "Rute" << endl;
    garis();
    for (int i = 1; i < jaringan.jumlahTitik(); i++) {
        cout << left << setw(8) << i << setw(10) << (to_string(dist[i]) + " km")
             << setw(16) << formatRupiah((long)dist[i] * TARIF_PER_KM)
             << teksRute(parent, i) << endl;
    }

    int tujuan = bacaAngka("\nPilih kota tujuan (1-9, 0 = kembali): ", 0, 9);
    if (tujuan == 0) return;

    cout << "\nTujuan       : " << namaTitik(tujuan) << endl;
    cout << "Rute         : " << teksRute(parent, tujuan) << endl;
    cout << "Jarak total  : " << dist[tujuan] << " km" << endl;
    cout << "Ongkos kirim : " << dist[tujuan] << " km x " << formatRupiah(TARIF_PER_KM)
         << " = " << formatRupiah((long)dist[tujuan] * TARIF_PER_KM) << endl;
}

void menuMST() {
    cout << "=== JALUR DISTRIBUSI UTAMA (MST - Kruskal) ===" << endl;
    int total;
    vector<Edge> mst = jaringan.kruskal(total);

    cout << "\nSisi-sisi pada MST:" << endl;
    for (int i = 0; i < mst.size(); i++) {
        cout << i + 1 << ". " << mst[i].from << " - " << mst[i].to
             << " (jarak " << mst[i].weight << " km)" << endl;
    }
    garis();
    cout << "Total jarak jalur utama   : " << total << " km" << endl;
    cout << "Biaya operasional minimum : " << total << " km x " << formatRupiah(TARIF_PER_KM)
         << " = " << formatRupiah((long)total * TARIF_PER_KM) << endl;
}

// ============================================================
// INISIALISASI DATA & FUNGSI UTAMA (MAIN)
// ============================================================
void tambahPaket(int id, string nama, string kategori, long biaya) {
    Paket p = {id, nama, kategori, biaya};
    daftarPaket.push_back(p);
    hashPaket.insert(id, p);
}

void isiData() {
    tambahPaket(101, "Laptop Kerja 14 Inch", "Elektronik", 45000);
    tambahPaket(102, "Monitor LED 24 Inch", "Elektronik", 65000);
    tambahPaket(103, "Keyboard Mechanical", "Elektronik", 25000);
    tambahPaket(104, "Powerbank 20.000 mAh", "Elektronik", 20000);
    tambahPaket(105, "Printer Inkjet", "Elektronik", 75000);
    tambahPaket(106, "Berkas Kontrak Kerja", "Dokumen", 15000);
    tambahPaket(107, "Ijazah & Transkrip", "Dokumen", 18000);
    tambahPaket(108, "Sertifikat Tanah", "Dokumen", 22000);
    tambahPaket(109, "Buku Katalog Produk", "Dokumen", 12000);
    tambahPaket(110, "Dokumen Pajak Tahunan", "Dokumen", 16000);
    tambahPaket(111, "Jaket Denim Tebal", "Pakaian", 28000);
    tambahPaket(112, "Sepatu Lari Olahraga", "Pakaian", 32000);
    tambahPaket(113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000);
    tambahPaket(114, "Tas Ransel Gunung", "Pakaian", 40000);
    tambahPaket(115, "Kaos Polos (1 Lusin)", "Pakaian", 35000);
    tambahPaket(116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000);
    tambahPaket(117, "Kue Kering Lebaran", "Makanan", 30000);
    tambahPaket(118, "Madu Hutan Murni", "Makanan", 26000);
    tambahPaket(119, "Keripik Pisang Cokelat", "Makanan", 14000);
    tambahPaket(120, "Rendang Kemasan Vakum", "Makanan", 28000);

    jaringan.addEdge(0, 1, 4);
    jaringan.addEdge(0, 2, 6);
    jaringan.addEdge(0, 3, 5);
    jaringan.addEdge(1, 4, 7);
    jaringan.addEdge(1, 5, 3);
    jaringan.addEdge(2, 3, 2);
    jaringan.addEdge(2, 6, 8);
    jaringan.addEdge(3, 5, 6);
    jaringan.addEdge(3, 6, 4);
    jaringan.addEdge(4, 7, 5);
    jaringan.addEdge(4, 8, 9);
    jaringan.addEdge(5, 7, 4);
    jaringan.addEdge(5, 9, 10);
    jaringan.addEdge(6, 9, 3);
    jaringan.addEdge(7, 8, 2);
    jaringan.addEdge(8, 9, 6);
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
