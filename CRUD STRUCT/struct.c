#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "struct.h"

#define MAX 50       /* kapasitas maksimal tiap list */
#define MAX_SKS 24

/* ================= DATA ================= */
struct Mahasiswa mhs[MAX];
int jumlahMhs = 0;

struct MataKuliah mk[MAX];
int jumlahMk = 0;

struct KRS krs[MAX];
int jumlahKrs = 0;

/* ================= FUNGSI BANTU ================= */
void bersihLayar() {
    system("cls");
}

void tekanEnter() {
    printf("\nTekan Enter untuk lanjut...");
    getchar();   /* membuang Enter sisa scanf */
    getchar();   /* menunggu Enter dari pengguna */
}

void garis(int n) {   /* mencetak n tanda '-' */
    for (int i = 0; i < n; i++)
        printf("-");
}

/* mengembalikan index mahasiswa, atau -1 jika tidak ada */
int cariMhs(const char *nim) {
    for (int i = 0; i < jumlahMhs; i++)
        if (strcmp(mhs[i].nim, nim) == 0) return i;
    return -1;
}

/* mengembalikan index mata kuliah, atau -1 jika tidak ada */
int cariMk(const char *kode) {
    for (int i = 0; i < jumlahMk; i++)
        if (strcmp(mk[i].kode, kode) == 0) return i;
    return -1;
}

int hitungSks(const char *nim) {
    int total = 0;
    for (int i = 0; i < jumlahKrs; i++)
        if (strcmp(krs[i].nim, nim) == 0) total += krs[i].sks;
    return total;
}

void hapusKrsIndex(int idx) {
    for (int i = idx; i < jumlahKrs - 1; i++) {
        krs[i] = krs[i + 1];
        krs[i].no = i + 1;
    }
    jumlahKrs--;
}

/* ================= SIMPAN & MUAT FILE ================= */
void simpanData() {
    FILE *f;

    f = fopen("mahasiswa.txt", "w");
    if (f != NULL) {
        for (int i = 0; i < jumlahMhs; i++) {
            fprintf(f, "%d|%s|%s|%s\n", mhs[i].no, mhs[i].nim, mhs[i].nama, mhs[i].prodi);
        }
        fclose(f);
    }

    f = fopen("matakuliah.txt", "w");
    if (f != NULL) {
        for (int i = 0; i < jumlahMk; i++) {
            fprintf(f, "%d|%s|%s|%d\n", mk[i].no, mk[i].kode, mk[i].nama, mk[i].sks);
        }
        fclose(f);
    }

    f = fopen("krs.txt", "w");
    if (f != NULL) {
        for (int i = 0; i < jumlahKrs; i++) {
            fprintf(f, "%d|%s|%s|%s|%d\n", krs[i].no, krs[i].nim,
                    krs[i].kode, krs[i].matkul, krs[i].sks);
        }
        fclose(f);
    }
}

void muatData() {
    FILE *f;

    f = fopen("mahasiswa.txt", "r");
    if (f != NULL) {
        while (jumlahMhs < MAX &&
               fscanf(f, "%d|%29[^|]|%99[^|]|%79[^\n]\n",
                      &mhs[jumlahMhs].no, mhs[jumlahMhs].nim,
                      mhs[jumlahMhs].nama, mhs[jumlahMhs].prodi) == 4) {
            jumlahMhs++;
        }
        fclose(f);
    }

    f = fopen("matakuliah.txt", "r");
    if (f != NULL) {
        while (jumlahMk < MAX &&
               fscanf(f, "%d|%29[^|]|%99[^|]|%d\n",
                      &mk[jumlahMk].no, mk[jumlahMk].kode,
                      mk[jumlahMk].nama, &mk[jumlahMk].sks) == 4) {
            jumlahMk++;
        }
        fclose(f);
    }

    f = fopen("krs.txt", "r");
    if (f != NULL) {
        while (jumlahKrs < MAX &&
               fscanf(f, "%d|%29[^|]|%29[^|]|%99[^|]|%d\n",
                      &krs[jumlahKrs].no, krs[jumlahKrs].nim,
                      krs[jumlahKrs].kode, krs[jumlahKrs].matkul,
                      &krs[jumlahKrs].sks) == 5) {
            jumlahKrs++;
        }
        fclose(f);
    }
}

/* ================= MAHASISWA ================= */
void tampilMahasiswa() {
    int lebarNim = 3, lebarNama = 4, lebarProdi = 5;

    for (int i = 0; i < jumlahMhs; i++) {
        if (strlen(mhs[i].nim)   > lebarNim)   lebarNim   = strlen(mhs[i].nim);
        if (strlen(mhs[i].nama)  > lebarNama)  lebarNama  = strlen(mhs[i].nama);
        if (strlen(mhs[i].prodi) > lebarProdi) lebarProdi = strlen(mhs[i].prodi);
    }

    printf("LIST MAHASISWA (%d/%d)\n", jumlahMhs, MAX);

    printf("+----+");
    garis(lebarNim + 2); printf("+");
    garis(lebarNama + 2); printf("+");
    garis(lebarProdi + 2);
    printf("+\n");
    printf("| No | %-*s | %-*s | %-*s |\n", lebarNim, "NIM", lebarNama, "Nama", lebarProdi, "Prodi");
    printf("+----+"); garis(lebarNim + 2);
    printf("+"); garis(lebarNama + 2);
    printf("+"); garis(lebarProdi + 2);
    printf("+\n");

    for (int i = 0; i < jumlahMhs; i++) {
        printf("| %-2d | %-*s | %-*s | %-*s |\n", mhs[i].no,
               lebarNim, mhs[i].nim, lebarNama, mhs[i].nama, lebarProdi, mhs[i].prodi);
    }

    printf("+----+");
    garis(lebarNim + 2); printf("+");
    garis(lebarNama + 2); printf("+");
    garis(lebarProdi + 2);
    printf("+\n");
}

void tambahMahasiswa() {
    if (jumlahMhs >= MAX) {
        printf("Data penuh!\n");
        return;
    }

    struct Mahasiswa m;
    m.no = jumlahMhs + 1;

    printf("NIM   : ");  scanf(" %29[^\n]", m.nim);

    /* cegah NIM ganda */
    if (cariMhs(m.nim) >= 0) {
        printf("NIM sudah ada!\n");
        return;
    }

    printf("Nama  : ");  scanf(" %99[^\n]", m.nama);
    printf("Prodi : ");  scanf(" %79[^\n]", m.prodi);

    mhs[jumlahMhs] = m;
    jumlahMhs++;
    simpanData();
    printf("Berhasil ditambahkan.\n");
}

/*Ketik - jika tidak ingin diubah */
void ubahMahasiswa() {
    int no;
    char nim[30], nama[100], prodi[80];

    printf("Nomor yang diubah: ");
    scanf("%d", &no);

    if (no < 1 || no > jumlahMhs) {
        printf("Nomor tidak ditemukan!\n");
        return;
    }

    struct Mahasiswa *p = &mhs[no - 1];

    printf("(ketik - jika tidak ingin diubah)\n");
    printf("NIM   [%s] : ", p->nim);    scanf(" %29[^\n]", nim);
    printf("Nama  [%s] : ", p->nama);   scanf(" %99[^\n]", nama);
    printf("Prodi [%s] : ", p->prodi);  scanf(" %79[^\n]", prodi);

    /* cegah NIM ganda */
    if (strcmp(nim, "-") != 0 && strcmp(nim, p->nim) != 0 && cariMhs(nim) >= 0) {
        printf("NIM sudah dipakai mahasiswa lain! Tidak ada yang diubah.\n");
        return;
    }

    if (strcmp(nim, "-") != 0) {
        /* NIM berubah: KRS milik mahasiswa ini ikut diperbarui */
        for (int i = 0; i < jumlahKrs; i++)
            if (strcmp(krs[i].nim, p->nim) == 0) strcpy(krs[i].nim, nim);
        strcpy(p->nim, nim);
    }
    if (strcmp(nama, "-") != 0)  strcpy(p->nama, nama);
    if (strcmp(prodi, "-") != 0) strcpy(p->prodi, prodi);

    simpanData();
    printf("Berhasil diubah (KRS terkait ikut diperbarui).\n");
}

void hapusMahasiswa() {
    int no;
    printf("Nomor yang dihapus: ");
    scanf("%d", &no);

    if (no < 1 || no > jumlahMhs) {
        printf("Nomor tidak ditemukan!\n");
        return;
    }

    char nimHapus[30];
    strcpy(nimHapus, mhs[no - 1].nim);   /* simpan dulu sebelum data digeser */

    for (int i = no - 1; i < jumlahMhs - 1; i++) {
        mhs[i] = mhs[i + 1];
        mhs[i].no = i + 1;
    }
    jumlahMhs--;

    /* hapus KRS milik mahasiswa tersebut */
    for (int i = jumlahKrs - 1; i >= 0; i--)
        if (strcmp(krs[i].nim, nimHapus) == 0) hapusKrsIndex(i);

    simpanData();
    printf("Berhasil dihapus (KRS terkait ikut dihapus).\n");
}

void menuMahasiswa() {
    int pilih;
    do {
        bersihLayar();
        tampilMahasiswa();
        printf("\n1. Tambah mahasiswa\n");
        printf("2. Ubah mahasiswa\n");
        printf("3. Hapus mahasiswa\n");
        printf("4. Kembali ke menu awal\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        if (pilih == 1) { tambahMahasiswa(); tekanEnter(); }
        if (pilih == 2) { ubahMahasiswa();   tekanEnter(); }
        if (pilih == 3) { hapusMahasiswa();  tekanEnter(); }
    } while (pilih != 4);
}

/* ================= MATA KULIAH ================= */
void tampilMk() {
    int lebarKode = 7, lebarNama = 11;

    for (int i = 0; i < jumlahMk; i++) {
        if (strlen(mk[i].kode) > lebarKode) lebarKode = strlen(mk[i].kode);
        if (strlen(mk[i].nama) > lebarNama) lebarNama = strlen(mk[i].nama);
    }

    printf("LIST MATA KULIAH (%d/%d)\n", jumlahMk, MAX);

    printf("+----+"); garis(lebarKode + 2);
    printf("+"); garis(lebarNama + 2);
    printf("+-----+\n");
    printf("| No | %-*s | %-*s | SKS |\n", lebarKode, "Kode MK", lebarNama, "Mata Kuliah");
    printf("+----+"); garis(lebarKode + 2);
    printf("+"); garis(lebarNama + 2);
    printf("+-----+\n");

    for (int i = 0; i < jumlahMk; i++) {
        printf("| %-2d | %-*s | %-*s | %-3d |\n", mk[i].no,
               lebarKode, mk[i].kode, lebarNama, mk[i].nama, mk[i].sks);
    }

    printf("+----+"); garis(lebarKode + 2);
    printf("+"); garis(lebarNama + 2);
    printf("+-----+\n");
}

void tambahMk() {
    if (jumlahMk >= MAX) {
        printf("Data penuh!\n");
        return;
    }

    struct MataKuliah m;
    m.no = jumlahMk + 1;

    printf("Kode MK     : ");  scanf(" %29[^\n]", m.kode);

    /* cegah kode ganda */
    if (cariMk(m.kode) >= 0) {
        printf("Kode MK sudah ada!\n");
        return;
    }

    printf("Mata Kuliah : ");  scanf(" %99[^\n]", m.nama);
    printf("SKS         : ");  scanf("%d", &m.sks);

    if (m.sks < 1 || m.sks > 6) {
        printf("SKS harus 1 sampai 6!\n");
        return;
    }

    mk[jumlahMk] = m;
    jumlahMk++;
    simpanData();
    printf("Berhasil ditambahkan.\n");
}

/* UPDATE: ubah kode, nama, SKS. Ketik - jika tidak ingin diubah */
void ubahMk() {
    int no;
    char kode[30], nama[100], sksStr[20];

    printf("Nomor yang diubah: ");
    scanf("%d", &no);

    if (no < 1 || no > jumlahMk) {
        printf("Nomor tidak ditemukan!\n");
        return;
    }

    struct MataKuliah *p = &mk[no - 1];

    printf("(ketik - jika tidak ingin diubah)\n");
    printf("Kode MK     [%s] : ", p->kode);   scanf(" %29[^\n]", kode);
    printf("Mata Kuliah [%s] : ", p->nama);   scanf(" %99[^\n]", nama);
    printf("SKS         [%d] : ", p->sks);    scanf(" %19[^\n]", sksStr);

    /* cegah kode ganda */
    if (strcmp(kode, "-") != 0 && strcmp(kode, p->kode) != 0 && cariMk(kode) >= 0) {
        printf("Kode MK sudah dipakai! Tidak ada yang diubah.\n");
        return;
    }

    int sksBaru = p->sks;
    if (strcmp(sksStr, "-") != 0) sksBaru = atoi(sksStr);

    if (sksBaru < 1 || sksBaru > 6) {
        printf("SKS harus 1 sampai 6! Tidak ada yang diubah.\n");
        return;
    }

    /* jika SKS berubah, pastikan tidak ada mahasiswa yang melebihi batas */
    if (sksBaru != p->sks) {
        for (int i = 0; i < jumlahKrs; i++) {
            if (strcmp(krs[i].kode, p->kode) == 0 &&
                hitungSks(krs[i].nim) - p->sks + sksBaru > MAX_SKS) {
                printf("Gagal: total SKS mahasiswa %s akan melebihi %d!\n", krs[i].nim, MAX_SKS);
                return;
            }
        }
    }

    char kodeLama[30];
    strcpy(kodeLama, p->kode);   /* simpan kode lama untuk mencari KRS terkait */

    if (strcmp(kode, "-") != 0) strcpy(p->kode, kode);
    if (strcmp(nama, "-") != 0) strcpy(p->nama, nama);
    p->sks = sksBaru;

    /* perbarui KRS yang memakai mata kuliah ini */
    for (int i = 0; i < jumlahKrs; i++) {
        if (strcmp(krs[i].kode, kodeLama) == 0) {
            strcpy(krs[i].kode, p->kode);
            strcpy(krs[i].matkul, p->nama);
            krs[i].sks = p->sks;
        }
    }

    simpanData();
    printf("Berhasil diubah (KRS terkait ikut diperbarui).\n");
}

void hapusMk() {
    int no;
    printf("Nomor yang dihapus: ");
    scanf("%d", &no);

    if (no < 1 || no > jumlahMk) {
        printf("Nomor tidak ditemukan!\n");
        return;
    }

    char kodeHapus[30];
    strcpy(kodeHapus, mk[no - 1].kode);   /* simpan dulu sebelum data digeser */

    for (int i = no - 1; i < jumlahMk - 1; i++) {
        mk[i] = mk[i + 1];
        mk[i].no = i + 1;
    }
    jumlahMk--;

    /* hapus KRS yang memakai mata kuliah tersebut */
    for (int i = jumlahKrs - 1; i >= 0; i--)
        if (strcmp(krs[i].kode, kodeHapus) == 0) hapusKrsIndex(i);

    simpanData();
    printf("Berhasil dihapus (KRS terkait ikut dihapus).\n");
}

void menuMk() {
    int pilih;
    do {
        bersihLayar();
        tampilMk();
        printf("\n1. Tambah mata kuliah\n");
        printf("2. Ubah mata kuliah\n");
        printf("3. Hapus mata kuliah\n");
        printf("4. Kembali ke menu awal\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        if (pilih == 1) { tambahMk(); tekanEnter(); }
        if (pilih == 2) { ubahMk();   tekanEnter(); }
        if (pilih == 3) { hapusMk();  tekanEnter(); }
    } while (pilih != 4);
}

/* ================= KRS ================= */
void tampilKrs() {
    int lebarNim = 3, lebarNama = 4, lebarKode = 7, lebarMatkul = 11;

    for (int i = 0; i < jumlahKrs; i++) {
        int m = cariMhs(krs[i].nim);
        if (strlen(krs[i].nim) > lebarNim) lebarNim = strlen(krs[i].nim);
        if (m >= 0 && strlen(mhs[m].nama) > lebarNama) lebarNama = strlen(mhs[m].nama);
        if (strlen(krs[i].kode)   > lebarKode)   lebarKode   = strlen(krs[i].kode);
        if (strlen(krs[i].matkul) > lebarMatkul) lebarMatkul = strlen(krs[i].matkul);
    }

    printf("LIST KRS (%d/%d)\n", jumlahKrs, MAX);

    printf("+----+"); garis(lebarNim + 2); printf("+"); garis(lebarNama + 2);
    printf("+"); garis(lebarKode + 2); printf("+"); garis(lebarMatkul + 2);
    printf("+-----+\n");
    printf("| No | %-*s | %-*s | %-*s | %-*s | SKS |\n",
           lebarNim, "NIM", lebarNama, "Nama",
           lebarKode, "Kode MK", lebarMatkul, "Mata Kuliah");
    printf("+----+"); garis(lebarNim + 2); printf("+"); garis(lebarNama + 2);
    printf("+"); garis(lebarKode + 2); printf("+"); garis(lebarMatkul + 2);
    printf("+-----+\n");

    for (int i = 0; i < jumlahKrs; i++) {
        int m = cariMhs(krs[i].nim);
        printf("| %-2d | %-*s | %-*s | %-*s | %-*s | %-3d |\n", krs[i].no,
               lebarNim, krs[i].nim,
               lebarNama, (m >= 0) ? mhs[m].nama : "-",
               lebarKode, krs[i].kode,
               lebarMatkul, krs[i].matkul, krs[i].sks);
    }

    printf("+----+"); garis(lebarNim + 2); printf("+"); garis(lebarNama + 2);
    printf("+"); garis(lebarKode + 2); printf("+"); garis(lebarMatkul + 2);
    printf("+-----+\n");
}

/* Tambah KRS: input NIM, lalu input kode MK dari list mata kuliah */
void tambahKrs() {
    char nim[30], kode[30];

    if (jumlahKrs >= MAX) {
        printf("Data penuh!\n");
        return;
    }
    if (jumlahMhs == 0) {
        printf("Daftar mahasiswa masih kosong!\n");
        return;
    }
    if (jumlahMk == 0) {
        printf("Daftar mata kuliah masih kosong!\n");
        return;
    }

    /* 1. input NIM */
    printf("\n");
    tampilMahasiswa();
    printf("\nMasukkan NIM mahasiswa : ");
    scanf(" %29[^\n]", nim);

    int m = cariMhs(nim);
    if (m < 0) {
        printf("NIM tidak ditemukan!\n");
        return;
    }
    printf("Mahasiswa              : %s (%s)\n", mhs[m].nama, mhs[m].prodi);
    printf("SKS saat ini           : %d/%d\n", hitungSks(nim), MAX_SKS);

    /* 2. input kode MK berdasarkan list mata kuliah */
    printf("\n");
    tampilMk();
    printf("\nMasukkan kode MK       : ");
    scanf(" %29[^\n]", kode);

    int k = cariMk(kode);
    if (k < 0) {
        printf("Kode MK tidak ditemukan!\n");
        return;
    }

    /* cegah mahasiswa yang sama mengambil MK yang sama dua kali */
    for (int i = 0; i < jumlahKrs; i++) {
        if (strcmp(krs[i].nim, nim) == 0 && strcmp(krs[i].kode, mk[k].kode) == 0) {
            printf("Mahasiswa ini sudah mengambil mata kuliah tersebut!\n");
            return;
        }
    }

    /* cek batas SKS */
    if (hitungSks(nim) + mk[k].sks > MAX_SKS) {
        printf("Total SKS melebihi batas %d!\n", MAX_SKS);
        return;
    }

    struct KRS baru;
    baru.no = jumlahKrs + 1;
    strcpy(baru.nim, mhs[m].nim);
    strcpy(baru.kode, mk[k].kode);
    strcpy(baru.matkul, mk[k].nama);
    baru.sks = mk[k].sks;

    krs[jumlahKrs] = baru;
    jumlahKrs++;
    simpanData();
    printf("Berhasil: %s mengambil %s - %s (%d SKS)\n",
           mhs[m].nama, baru.kode, baru.matkul, baru.sks);
}

/* UPDATE: ubah NIM dan/atau kode MK. Ketik - jika tidak ingin diubah */
void ubahKrs() {
    int no;
    char nim[30], kode[30];

    printf("Nomor yang diubah: ");
    scanf("%d", &no);

    if (no < 1 || no > jumlahKrs) {
        printf("Nomor tidak ditemukan!\n");
        return;
    }

    int idx = no - 1;

    printf("(ketik - jika tidak ingin diubah)\n");
    printf("NIM     [%s] : ", krs[idx].nim);    scanf(" %29[^\n]", nim);
    printf("Kode MK [%s] : ", krs[idx].kode);   scanf(" %29[^\n]", kode);

    if (strcmp(nim, "-") == 0)  strcpy(nim, krs[idx].nim);
    if (strcmp(kode, "-") == 0) strcpy(kode, krs[idx].kode);

    int m = cariMhs(nim);
    if (m < 0) {
        printf("NIM tidak ditemukan!\n");
        return;
    }
    int k = cariMk(kode);
    if (k < 0) {
        printf("Kode MK tidak ditemukan!\n");
        return;
    }

    /* cegah duplikat (selain baris yang sedang diubah) */
    for (int i = 0; i < jumlahKrs; i++) {
        if (i != idx && strcmp(krs[i].nim, nim) == 0 && strcmp(krs[i].kode, kode) == 0) {
            printf("Mahasiswa ini sudah mengambil mata kuliah tersebut!\n");
            return;
        }
    }

    /* cek batas SKS; baris lama tidak dihitung jika NIM-nya sama */
    int total = hitungSks(nim);
    if (strcmp(krs[idx].nim, nim) == 0) total -= krs[idx].sks;
    if (total + mk[k].sks > MAX_SKS) {
        printf("Total SKS melebihi batas %d!\n", MAX_SKS);
        return;
    }

    strcpy(krs[idx].nim, mhs[m].nim);
    strcpy(krs[idx].kode, mk[k].kode);
    strcpy(krs[idx].matkul, mk[k].nama);
    krs[idx].sks = mk[k].sks;

    simpanData();
    printf("Berhasil diubah.\n");
}

void hapusKrs() {
    int no;
    printf("Nomor yang dihapus: ");
    scanf("%d", &no);

    if (no < 1 || no > jumlahKrs) {
        printf("Nomor tidak ditemukan!\n");
        return;
    }

    hapusKrsIndex(no - 1);
    simpanData();
    printf("Berhasil dihapus.\n");
}

/* Lihat KRS satu mahasiswa + total SKS */
void lihatKrsMahasiswa() {
    char nim[30];
    printf("Masukkan NIM mahasiswa: ");
    scanf(" %29[^\n]", nim);

    int m = cariMhs(nim);
    if (m < 0) {
        printf("NIM tidak ditemukan!\n");
        return;
    }

    printf("\nKRS %s - %s (%s)\n", mhs[m].nim, mhs[m].nama, mhs[m].prodi);
    int n = 0;
    for (int i = 0; i < jumlahKrs; i++) {
        if (strcmp(krs[i].nim, nim) == 0) {
            n++;
            printf("%d. %-10s %-30s %d SKS\n", n, krs[i].kode, krs[i].matkul, krs[i].sks);
        }
    }
    if (n == 0) printf("(belum ada mata kuliah yang diambil)\n");
    printf("Total SKS: %d/%d\n", hitungSks(nim), MAX_SKS);
}

void menuKrs() {
    int pilih;
    do {
        bersihLayar();
        tampilKrs();
        printf("\n1. Tambah KRS\n");
        printf("2. Ubah KRS\n");
        printf("3. Hapus KRS\n");
        printf("4. Lihat KRS per mahasiswa\n");
        printf("5. Kembali ke menu awal\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        if (pilih == 1) { tambahKrs();          tekanEnter(); }
        if (pilih == 2) { ubahKrs();            tekanEnter(); }
        if (pilih == 3) { hapusKrs();           tekanEnter(); }
        if (pilih == 4) { lihatKrsMahasiswa();  tekanEnter(); }
    } while (pilih != 5);
}

/* ================= MAIN ================= */
int main() {
    int pilih;

    muatData();   /* baca data dari file */

    do {
        bersihLayar();
        printf("=== MENU UTAMA ===\n");
        printf("1. Lihat list mahasiswa\n");
        printf("2. Lihat list mata kuliah\n");
        printf("3. Lihat list KRS\n");
        printf("0. Keluar\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        if (pilih == 1) menuMahasiswa();
        if (pilih == 2) menuMk();
        if (pilih == 3) menuKrs();
    } while (pilih != 0);

    return 0;
}
