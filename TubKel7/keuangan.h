#ifndef KEUANGAN_H
#define KEUANGAN_H

#include <stdio.h>

// Fungsi untuk mengelola keuangan selama 7 hari
void kelolaKeuangan(float *saldoUtama, float pengeluaran[],
                    float *totalPengeluaran) {

    // Nama hari dalam satu minggu
    const char *namaHari[] = {
        "Senin", "Selasa", "Rabu", "Kamis",
        "Jumat", "Sabtu", "Minggu"
    };

    int i;

    // Mengatur total pengeluaran menjadi 0
    *totalPengeluaran = 0;

    // Judul program
    printf("\n+===================================+\n");
    printf("|       KELOLA KEUANGAN MINGGUAN    |\n");
    printf("+===================================+\n");

    printf("Uang saku saat ini: Rp %.2f\n", *saldoUtama);

    // Input pengeluaran selama 7 hari
    for (i = 0; i < 7; i++) {
        while (1) {
            char input[100];
            char tambahan;

            printf("\nHari ke-%d (%s) : Rp ", i + 1, namaHari[i]);

            if(fgets(input, sizeof(input), stdin) == NULL) {
                continue;
            }

            if (sscanf(input, " %f %c", &pengeluaran[i], &tambahan) != 1 || pengeluaran[i] < 0) {
                printf("[!] Input tidak valid! Masukkan angka positif >= 0.\n");

                continue;
            }

            break;
        }
    
        // Menjumlahkan seluruh pengeluaran
        *totalPengeluaran += pengeluaran[i];
    }


    // Menghitung sisa uang saku
    *saldoUtama -= *totalPengeluaran;

    // Menampilkan tabel pengeluaran
    printf("\n+--------+---------------------+\n");
    printf("| Hari   | Pengeluaran (Rp)    |\n");
    printf("+--------+---------------------+\n");

    for (i = 0; i < 7; i++) {
        printf("| %-6s | %19.2f |\n",
               namaHari[i], pengeluaran[i]);
    }

    printf("+--------+---------------------+\n");

    // Menampilkan ringkasan keuangan
    printf("Total Pengeluaran : Rp %.2f\n",
           *totalPengeluaran);

    printf("Sisa Uang Saku    : Rp %.2f\n",
           *saldoUtama);

    // Mengecek kondisi keuangan
    if (*saldoUtama < 0) {
        printf("[!] PERINGATAN! Saldo minus. Pengeluaran melebihi uang saku!\n");
    } else if (*saldoUtama >= 50000) {
        printf("[OK] Status keuangan aman. Tetap bijak!\n");
    } else {
        printf("[!] Status keuangan menipis. Hemat pengeluaran!\n");
    }
}


// Fungsi untuk mengekspor laporan ke file TXT
void eksporLaporanTxt(char nama[], char nim[],
                      float totalPengeluaran,
                      float saldoUtama,
                      float pengeluaran[]) {

    // Membuka file untuk menyimpan laporan
    FILE *fp = fopen("laporan_keuangan.txt", "w");

    // Mengecek apakah file berhasil dibuka
    if (fp == NULL) {
        printf("[!] Gagal Membuat File Laporan!\n");
        return;
    }

    const char *namaHari[] = {
        "Senin", "Selasa", "Rabu", "Kamis",
        "Jumat", "Sabtu", "Minggu"
    };

    int i;

    // Menulis identitas anak kost ke dalam file
    fprintf(fp, "========================================\n");
    fprintf(fp, "       LAPORAN KEUANGAN ANAK KOST       \n");
    fprintf(fp, "========================================\n");

    fprintf(fp, "Nama Anak Kost : %s\n", nama);
    fprintf(fp, "NIM            : %s\n", nim);

    fprintf(fp, "\nRIWAYAT PENGELUARAN MINGGUAN\n");

    // Menulis riwayat pengeluaran selama 7 hari
    for (i = 0; i < 7; i++) {
        fprintf(fp, "%s : Rp %.2f\n",
                namaHari[i], pengeluaran[i]);
    }

    // Menulis total dan sisa uang
    fprintf(fp, "\nTotal Keluar : Rp %.2f\n",
            totalPengeluaran);

    fprintf(fp, "Sisa Uang    : Rp %.2f\n",
            saldoUtama);

    // Menutup file setelah selesai digunakan
    fclose(fp);

    // Menampilkan informasi ekspor di terminal
    printf("\n+================================================+\n");
    printf("| [V] CATATAN BERHASIL DISIMPAN KE BERKAS .TXT   |\n");
    printf("+================================================+\n");

    printf("Nama Berkas : laporan_keuangan.txt\n");
    printf("Anak Kost   : %s (NIM: %s)\n", nama, nim);
    printf("Total Keluar: Rp %.2f\n", totalPengeluaran);
    printf("Sisa Uang   : Rp %.2f\n", saldoUtama);
    printf("Lokasi      : Folder program ini berada\n");

    printf("--------------------------------------------------\n");
    printf("Buka \"laporan_keuangan.txt\" Langsung di VS Code!\n");
}

#endif
