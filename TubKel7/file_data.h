#ifndef FILE_DATA_H
#define FILE_DATA_H

#include <stdio.h>
#include <string.h>
#include "hutang.h" // Butuh struct catatanHutang

void simpanDataKost(catatanHutang daftar[], int jumlahCatatan,
                    char listTugas[5][100], int status[], int jumlahTugas) {
    FILE *fp = fopen("data_kost.txt", "w");
    if (fp == NULL) {
        printf("\n[!] Gagal menyimpan data!\n");
        return;
    }

    // Bagian 1: Data Hutang Piutang
    fprintf(fp, "========================================\n");
    fprintf(fp, "         DATA HUTANG PIUTANG            \n");
    fprintf(fp, "========================================\n");
    fprintf(fp, "Total Catatan: %d\n\n", jumlahCatatan);

    for (int i = 0; i < jumlahCatatan; i++) {
        fprintf(fp, "Nama    : %s\n", daftar[i].nama);
        fprintf(fp, "Detail  : %d %d %d\n\n", daftar[i].jumlah, daftar[i].tipe, daftar[i].status);
    }

    // Bagian 2: Data To-Do List Tugas
    fprintf(fp, "========================================\n");
    fprintf(fp, "          DATA TO-DO LIST TUGAS         \n");
    fprintf(fp, "========================================\n");
    fprintf(fp, "Total Tugas: %d\n\n", jumlahTugas);

    for (int i = 0; i < jumlahTugas; i++) {
        fprintf(fp, "Status  : %d\n", status[i]);
        fprintf(fp, "Tugas   : %s\n\n", listTugas[i]);
    }

    fprintf(fp, "========================================\n");

    fclose(fp);
    printf("\n[V] Data hutang & to-do list berhasil disimpan ke \"data_kost.txt\"!\n");
}

void muatDataKost(catatanHutang daftar[], int *jumlahCatatan,
                  char listTugas[5][100], int status[], int *jumlahTugas) {
    FILE *fp = fopen("data_kost.txt", "r");
    if (fp == NULL) return;

    char baris[150];

    // Lewati 3 baris header Hutang Piutang
    for (int h = 0; h < 3; h++) {
        if (fgets(baris, sizeof(baris), fp) == NULL) {
            fclose(fp);
            return;
        }
    }

    if (fscanf(fp, "Total Catatan: %d\n\n", jumlahCatatan) != 1) {
        fclose(fp);
        return;
    }

    for (int i = 0; i < *jumlahCatatan; i++) {
        fgets(baris, sizeof(baris), fp);
        baris[strcspn(baris, "\n")] = '\0';
        // Ambil teks setelah "Nama    : " (10 karakter pertama)
        strcpy(daftar[i].nama, baris + 10);

        fscanf(fp, "Detail  : %d %d %d\n\n", &daftar[i].jumlah, &daftar[i].tipe, &daftar[i].status);
    }

    // Lewati 3 baris header To-Do List
    for (int h = 0; h < 3; h++) {
        fgets(baris, sizeof(baris), fp);
    }

    fscanf(fp, "Total Tugas: %d\n\n", jumlahTugas);

    for (int i = 0; i < *jumlahTugas; i++) {
        fscanf(fp, "Status  : %d\n", &status[i]);

        fgets(baris, sizeof(baris), fp);
        baris[strcspn(baris, "\n")] = '\0';
        // Ambil teks setelah "Tugas   : " (10 karakter pertama)
        strcpy(listTugas[i], baris + 10);
        fscanf(fp, "\n");
    }

    fclose(fp);
}

#endif