#include <stdio.h>
#include <string.h>
#include "umkm.h"

// =====================================================
// (APIM): penyimpanan file
// =====================================================

void muatData(struct Barang daftar[], int *jumlah) {
    FILE *f = fopen(FILE_DATA, "rb");
    if (f == NULL) {
        *jumlah = 0;
        return;
    }
    *jumlah = fread(daftar, sizeof(struct Barang), MAX_BARANG, f);
    fclose(f);
}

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
// (WIDI): tambah barang
// =====================================================

void tambahBarang(struct Barang daftar[], int *jumlah) {
    struct Barang b;
    int i, maxId = 0;

    if (*jumlah >= MAX_BARANG) {
        printf("Data penuh!\n");
        return;
    }

    for (i = 0; i < *jumlah; i++) {
        if (daftar[i].id > maxId) {
            maxId = daftar[i].id;
        }
    }
    b.id = maxId + 1;

    printf("Nama barang : ");
    scanf(" %29[^\n]", b.nama);
    printf("Harga beli  : ");
    scanf("%d", &b.hargaBeli);
    printf("Harga jual  : ");
    scanf("%d", &b.harga);
    printf("Stok awal   : ");
    scanf("%d", &b.stok);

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
// (MARCEL): lihat barang
// =====================================================

void lihatBarang(struct Barang daftar[], int jumlah) {
    int i, j;

    if (jumlah == 0) {
        printf("Warung mu masih kosong nich\n");
        return;
    }

    printf("\n%-5s %-20s %-10s %-10s %-6s\n", "ID", "Nama", "H.Beli", "H.Jual", "Stok");
    printf("------------------------------------------------------\n");

    for (i = 0; i < jumlah; i++) {
        printf("%-5d %-20s %-10d %-10d %-6d", daftar[i].id, daftar[i].nama, daftar[i].hargaBeli, daftar[i].harga, daftar[i].stok);

        if (daftar[i].stok <= 5) {
            printf(" (restock dong stok dah mau abis tuh) ");

            for (j = 0; j < daftar[i].stok; j++) {
                printf("!");
            }
        }
        printf("\n");
    }

    printf("------------------------------------------------------\n");
    printf("Modal       : Rp%d\n", hitungModal(daftar, jumlah));
    printf("Laba kotor  : Rp%d\n", hitungLabaKotor(daftar, jumlah));
    printf("Laba bersih : Rp%d\n", hitungLabaKotor(daftar, jumlah) - hitungModal(daftar, jumlah));
}

// =====================================================
// (RAJAM): cari, hapus & urutkan barang
// =====================================================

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

    for (i = idx; i < *jumlah - 1; i++) {
        daftar[i] = daftar[i + 1];
    }
    *jumlah = *jumlah - 1;
    simpanData(daftar, *jumlah);
    printf("Barang berhasil dihapus.\n");
}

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
    printf("Barang berhasil diurutkan berdasarkan nama (A-Z).\n");
}

// =====================================================
// (RIZKY GAK KOMTING): barang masuk & terjual
// =====================================================

int ubahStok(struct Barang *b, int jumlah) {
    if (b->stok + jumlah < 0) {
        return 0;
    }
    b->stok = b->stok + jumlah;
    return 1;
}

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

    if (!masuk) {
        banyak = -banyak;
    }

    if (ubahStok(&daftar[idx], banyak)) {
        simpanData(daftar, jumlah);
        printf("Stok %s sekarang: %d\n", daftar[idx].nama, daftar[idx].stok);
    } else {
        printf("Stok gak cukup bos\n");
    }
}

// =====================================================
// (RIZKY KOMTING): modal & laba kotor (rekursif)
// =====================================================

int hitungModal(struct Barang daftar[], int n) {
    if (n == 0) {
        return 0;
    }
    return daftar[n - 1].hargaBeli * daftar[n - 1].stok + hitungModal(daftar, n - 1);
}

int hitungLabaKotor(struct Barang daftar[], int n) {
    if (n == 0) {
        return 0;
    }
    return daftar[n - 1].harga * daftar[n - 1].stok + hitungLabaKotor(daftar, n - 1);
}

// =====================================================
// (MARCEL): menu utama
// =====================================================

int main() {
    struct Barang daftar[MAX_BARANG];
    int jumlah = 0;
    int pilih;

    muatData(daftar, &jumlah);

    do {
        printf("\n===== STOK WARUNG =====\n");
        printf("1. Lihat Barang\n");
        printf("2. Tambah Barang\n");
        printf("3. Barang Masuk\n");
        printf("4. Barang Terjual\n");
        printf("5. Hapus Barang\n");
        printf("6. Urutkan Barang\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1: lihatBarang(daftar, jumlah); break;
            case 2: tambahBarang(daftar, &jumlah); break;
            case 3: prosesStok(daftar, jumlah, 1); break;
            case 4: prosesStok(daftar, jumlah, 0); break;
            case 5: hapusBarang(daftar, &jumlah); break;
            case 6: urutkanBarang(daftar, jumlah); break;
            case 0:
                printf("Data udah di sep.Program selesai yo babai\n");
                break;
            default:
                printf("Menu belum ada\n");
        }
    } while (pilih != 0);

    return 0;
}
