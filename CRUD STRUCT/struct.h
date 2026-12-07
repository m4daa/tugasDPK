#ifndef STRUCT_H
#define STRUCT_H

/* ================= STRUCT ================= */
struct Mahasiswa {
    int  no;
    char nim[30];
    char nama[100];
    char prodi[80];
};

struct MataKuliah {
    int  no;
    char kode[30];
    char nama[100];
    int  sks;
};

struct KRS {
    int  no;
    char nim[30];
    char kode[30];
    char matkul[100];
    int  sks;
};

#endif
