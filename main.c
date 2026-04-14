#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struktur simpul untuk informasi buku
struct Buku {
    char kodeBuku[20];
    char judul[50];
    char penulis[50];
    char penerbit[50];
    char tahun[10];
    struct Buku* next;
};

struct Buku* head = NULL;

// Fungsi untuk mengecek keunikan kode buku
int isKodeUnik(char kode[]) {
    struct Buku* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->kodeBuku, kode) == 0) return 0; // Tidak unik
        temp = temp->next;
    }
    return 1; // Unik
}

// 1 & 2. Fungsi Tambah Data (Awal/Akhir) [cite: 7, 9]
void tambahData(int posisi) {
    struct Buku* baru = (struct Buku*)malloc(sizeof(struct Buku));
    printf("Masukkan Kode Buku: ");
    scanf("%s", baru->kodeBuku);

    if (!isKodeUnik(baru->kodeBuku)) {
        printf("Pesan Kesalahan: Kode buku sudah ada!\n");
        free(baru);
        return;
    }

    printf("Judul    : "); scanf(" %[^\n]s", baru->judul);
    printf("Penulis  : "); scanf(" %[^\n]s", baru->penulis);
    printf("Penerbit : "); scanf(" %[^\n]s", baru->penerbit);
    printf("Tahun    : "); scanf("%s", baru->tahun);
    baru->next = NULL;

    if (posisi == 1) { // Tambah di awal [cite: 7]
        baru->next = head;
        head = baru;
    } else { // Tambah di akhir [cite: 9]
        if (head == NULL) {
            head = baru;
        } else {
            struct Buku* temp = head;
            while (temp->next != NULL) temp = temp->next;
            temp->next = baru;
        }
    }
}


void ubahData() {
    char kode[20];
    printf("Masukkan kode buku: "); scanf("%s", kode);
    struct Buku* temp = head;

    while (temp != NULL && strcmp(temp->kodeBuku, kode) != 0) temp = temp->next;

    if (temp != NULL) {
        printf("\nData Buku ditemukan:\n");
        printf("1. Judul    : %s\n", temp->judul);
        printf("2. Penulis  : %s\n", temp->penulis);
        printf("3. Penerbit : %s\n", temp->penerbit);
        printf("4. Tahun    : %s\n", temp->tahun);

        int pil;
        printf("\nUbah field nomer? "); scanf("%d", &pil);
        switch(pil) {
            case 1: printf("Judul baru: "); scanf(" %[^\n]s", temp->judul); break;
            case 2: printf("Penulis baru: "); scanf(" %[^\n]s", temp->penulis); break;
            case 3: printf("Penerbit baru: "); scanf(" %[^\n]s", temp->penerbit); break;
            case 4: printf("Tahun baru: "); scanf("%s", temp->tahun); break;
            default: printf("Pilihan salah!\n");
        }
    } else {
        printf("Data tidak ditemukan!\n");
    }
}


void hapusData() {
    char kode[20];
    printf("Masukkan kode buku yang akan dihapus: "); scanf("%s", kode);
    struct Buku *temp = head, *prev = NULL;

    while (temp != NULL && strcmp(temp->kodeBuku, kode) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp != NULL) {
        printf("\nData Buku:\nJudul: %s\n", temp->judul);
        char yakin;
        printf("Yakin data diatas akan dihapus [Y/T]? "); scanf(" %c", &yakin);
        if (yakin == 'Y' || yakin == 'y') {
            if (prev == NULL) head = temp->next;
            else prev->next = temp->next;
            free(temp);
            printf("Data berhasil dihapus.\n");
        }
    } else {
        printf("Data tidak ditemukan!\n");
    }
}


void tampilkanData() {
    struct Buku* temp = head;
    while (temp != NULL) {
        printf("\nKode Buku: %s\n", temp->kodeBuku);
        printf("1. Judul    : %s\n2. Penulis  : %s\n3. Penerbit : %s\n4. Tahun    : %s\n",
               temp->judul, temp->penulis, temp->penerbit, temp->tahun);

        char pil;
        printf("(L) lanjutkan (K) Kembali ke menu: "); scanf(" %c", &pil);
        if (pil == 'K' || pil == 'k') return;
        temp = temp->next;
    }
}

int main() {
    int pilihan;
    do {
        printf("\n--- MENU DATA BUKU ---\n");
        printf("1. Tambah Awal\n2. Tambah Akhir\n3. Ubah Data\n4. Hapus Data\n5. Tampilkan List\n6. Selesai\nPilihan: ");
        scanf("%d", &pilihan);
        switch(pilihan) {
            case 1: tambahData(1); break;
            case 2: tambahData(2); break;
            case 3: ubahData(); break;
            case 4: hapusData(); break;
            case 5: tampilkanData(); break;
        }
    } while (pilihan != 6);
    return 0;
}
