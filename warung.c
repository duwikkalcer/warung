#include <stdio.h>
#include <string.h>
#include "warung.h"

// =====================================================
// ORANG 1 (APIM): penyimpanan file
// =====================================================

// baca semua data dari file biner ke array
void muatData(struct Barang daftar[], int *jumlah) {
    FILE *f = fopen(FILE_DATA, "rb");
    if (f == NULL) {
        // file belum ada, mulai dari data kosong
        *jumlah = 0;
        return;
    }
    *jumlah = fread(daftar, sizeof(struct Barang), MAX_BARANG, f);
    fclose(f);
}

// tulis seluruh isi array ke file biner
void simpanData(struct Barang daftar[], int jumlah) {
    FILE *f = fopen(FILE_DATA, "wb");
    if (f == NULL) {
        printf("Gagal menyimpan data!\n");
        return;
    }
    fwrite(daftar, sizeof(struct Barang), jumlah, f);
    fclose(f);
}

// =====================================================
// ORANG 2 (WIDI): tambah barang
// =====================================================

void tambahBarang(struct Barang daftar[], int *jumlah) {
    struct Barang b;
    int i, maxId = 0;

    if (*jumlah >= MAX_BARANG) {
        printf("Data penuh!\n");
        return;
    }

    // ID = ID terbesar + 1 (aman walau data sudah diurutkan)
    for (i = 0; i < *jumlah; i++) {
        if (daftar[i].id > maxId) {
            maxId = daftar[i].id;
        }
    }
    b.id = maxId + 1;

    printf("Nama barang : ");
    scanf(" %29[^\n]", b.nama); // maksimal 29 karakter agar tidak overflow
    printf("Harga beli  : ");
    scanf("%d", &b.hargaBeli);
    printf("Harga jual  : ");
    scanf("%d", &b.harga);
    printf("Stok awal   : ");
    scanf("%d", &b.stok);

    // validasi: tidak boleh minus
    if (b.hargaBeli < 0 || b.harga < 0 || b.stok < 0) {
        printf("Data tidak boleh minus!\n");
        return;
    }

    daftar[*jumlah] = b;
    *jumlah = *jumlah + 1;
    simpanData(daftar, *jumlah);
    printf("Barang berhasil ditambah (ID %d)\n", b.id);
}

// =====================================================
// ORANG 3 (MARCEL): lihat barang (menu utama ada di bagian main)
// =====================================================

void lihatBarang(struct Barang daftar[], int jumlah) {
    int i;

    if (jumlah == 0) {
        printf("Belum ada barang.\n");
        return;
    }

    printf("\n%-5s %-20s %-10s %-10s %-6s\n", "ID", "Nama", "H.Beli", "H.Jual", "Stok");
    printf("------------------------------------------------------\n");
    for (i = 0; i < jumlah; i++) {
        printf("%-5d %-20s %-10d %-10d %-6d", daftar[i].id, daftar[i].nama, daftar[i].hargaBeli, daftar[i].harga, daftar[i].stok);
        // penanda stok hampir habis
        if (daftar[i].stok < 5) {
            printf(" (menipis)");
        }
        printf("\n");
    }
}

// =====================================================
// ORANG 4 (RAJAM): cari & hapus barang
// =====================================================

// cari posisi barang berdasarkan ID, return -1 jika tidak ada
int cariIndex(struct Barang daftar[], int jumlah, int id) {
    int i;
    for (i = 0; i < jumlah; i++) {
        if (daftar[i].id == id) {
            return i;
        }
    }
    return -1;
}

void hapusBarang(struct Barang daftar[], int *jumlah) {
    int id, idx, i;

    printf("ID barang yang dihapus: ");
    scanf("%d", &id);

    idx = cariIndex(daftar, *jumlah, id);
    if (idx == -1) {
        printf("ID tidak ditemukan.\n");
        return;
    }

    // geser elemen setelahnya ke kiri untuk menutup celah
    for (i = idx; i < *jumlah - 1; i++) {
        daftar[i] = daftar[i + 1];
    }
    *jumlah = *jumlah - 1;
    simpanData(daftar, *jumlah);
    printf("Barang berhasil dihapus.\n");
}

// =====================================================
// ORANG 5 (RIZKY GAK KOMTING): barang masuk & terjual
// =====================================================

// jumlah positif = barang masuk, negatif = barang terjual
// return 1 jika berhasil, 0 jika stok tidak cukup
int ubahStok(struct Barang *b, int jumlah) {
    if (b->stok + jumlah < 0) {
        return 0;
    }
    b->stok = b->stok + jumlah;
    return 1;
}

// masuk = 1 untuk barang masuk, masuk = 0 untuk barang terjual
void prosesStok(struct Barang daftar[], int jumlah, int masuk) {
    int id, idx, banyak;

    printf("ID barang : ");
    scanf("%d", &id);
    idx = cariIndex(daftar, jumlah, id);
    if (idx == -1) {
        printf("ID tidak ditemukan.\n");
        return;
    }

    printf("Jumlah    : ");
    scanf("%d", &banyak);
    if (banyak <= 0) {
        printf("Jumlah harus lebih dari 0.\n");
        return;
    }

    // barang terjual = stok dikurangi
    if (!masuk) {
        banyak = -banyak;
    }

    if (ubahStok(&daftar[idx], banyak)) {
        simpanData(daftar, jumlah);
        printf("Stok %s sekarang: %d\n", daftar[idx].nama, daftar[idx].stok);
    } else {
        printf("Stok tidak cukup!\n");
    }
}

// =====================================================
// ORANG 6 (RIZKY KOMTING): urutkan & total nilai stok
// =====================================================

// bubble sort berdasarkan nama (A-Z)
void urutkanBarang(struct Barang daftar[], int jumlah) {
    int i, j;
    struct Barang temp;

    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - i - 1; j++) {
            if (strcmp(daftar[j].nama, daftar[j + 1].nama) > 0) {
                temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }
    simpanData(daftar, jumlah);
    printf("Barang diurutkan berdasarkan nama.\n");
}

// rekursif: jumlahkan harga x stok dari barang terakhir sampai pertama
int hitungNilaiStok(struct Barang daftar[], int n) {
    if (n == 0) {
        return 0;
    }
    return daftar[n - 1].harga * daftar[n - 1].stok + hitungNilaiStok(daftar, n - 1);
}

// =====================================================
// ORANG 3 (MARCEL): menu utama
// =====================================================

int main() {
    struct Barang daftar[MAX_BARANG];
    int jumlah = 0;
    int pilih;

    // muat data lama saat program dibuka
    muatData(daftar, &jumlah);

    do {
        printf("\n===== STOK WARUNG =====\n");
        printf("1. Lihat Barang\n");
        printf("2. Tambah Barang\n");
        printf("3. Barang Masuk\n");
        printf("4. Barang Terjual\n");
        printf("5. Hapus Barang\n");
        printf("6. Urutkan Barang\n");
        printf("7. Total Nilai Stok\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1: lihatBarang(daftar, jumlah); break;          // Marcel
            case 2: tambahBarang(daftar, &jumlah); break;        // Widi
            case 3: prosesStok(daftar, jumlah, 1); break;        // Rizky gak komting
            case 4: prosesStok(daftar, jumlah, 0); break;        // Rizky gak komting
            case 5: hapusBarang(daftar, &jumlah); break;         // Rajam
            case 6: urutkanBarang(daftar, jumlah); break;        // Rizky komting
            case 7:                                              // Rizky komting
                printf("Total nilai stok: Rp%d\n", hitungNilaiStok(daftar, jumlah));
                break;
            case 0:
                printf("Data tersimpan. Sampai jumpa!\n");
                break;
            default:
                printf("Menu tidak valid!\n");
        }
    } while (pilih != 0);

    return 0;
}
