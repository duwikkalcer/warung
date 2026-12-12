#ifndef WARUNG_H
#define WARUNG_H

// ===== ORANG 1 (APIM): struktur data & konstanta =====
#define MAX_BARANG 100
#define FILE_DATA "data_barang.dat"

struct Barang {
    int id;
    char nama[30];
    int hargaBeli;
    int harga; // harga jual
    int stok;
};

// ===== (APIM): penyimpanan file =====
void muatData(struct Barang daftar[], int *jumlah);
void simpanData(struct Barang daftar[], int jumlah);

// ===== (WIDI): tambah barang =====
void tambahBarang(struct Barang daftar[], int *jumlah);

// ===== (MARCEL): lihat barang & menu utama =====
void lihatBarang(struct Barang daftar[], int jumlah);

// ===== (RAJAM): cari, hapus & urutkan barang =====
int cariIndex(struct Barang daftar[], int jumlah, int id);
void hapusBarang(struct Barang daftar[], int *jumlah);
void urutkanBarang(struct Barang daftar[], int jumlah);

// ===== (RIZKY GAK KOMTING): barang masuk & terjual =====
int ubahStok(struct Barang *b, int jumlah);
void prosesStok(struct Barang daftar[], int jumlah, int masuk); // masuk: 1 = barang masuk, 0 = barang terjual

// ===== (RIZKY KOMTING): Modal & Laba Kotor (rekursif) =====
int hitungModal(struct Barang daftar[], int n);
int hitungLabaKotor(struct Barang daftar[], int n);

#endif
