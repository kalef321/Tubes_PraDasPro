#ifndef TODOLIST_H
#define TODOLIST_H

#include <stdio.h>
#include <stdlib.h>

/*
====================================================
FUNGSI 2: TO-DO LIST ANAK KOST
====================================================

Tujuan:
Mengelola daftar tugas harian anak kost.

Fitur yang tersedia:
1. Melihat daftar tugas.
2. Menambahkan tugas baru.
3. Menandai tugas selesai.
0. Kembali ke menu utama.

Materi yang digunakan:
- Array 2D untuk menyimpan nama tugas.
- Array 1D untuk menyimpan status tugas.
- Do-while untuk mengulang menu.
- Switch-case untuk menentukan pilihan.
- Pointer untuk mengakses jumlah dan status tugas.
- Fgets() untuk membaca input nama tugas.
*/

void toDoList(char listTugas[5][100], int *status, int *jumlahTugas) {

    // Variabel untuk menyimpan pilihan menu pengguna
    int pilihan;

    // Variabel untuk membantu perulangan daftar tugas
    int i;

    // Variabel untuk menyimpan nomor tugas yang dipilih
    int nomorTugas;

    /*
    Do-while digunakan agar menu terus ditampilkan
    sampai pengguna memilih angka 0.
    */

    do {
        // Menampilkan judul menu To-Do List dan pilihan menu
        printf("\n====================================\n");
        printf("|      TO-DO LIST ANAK KOST           |\n");
        printf("|=====================================|\n");
        printf("|[1] Lihat Daftar Tugas               |\n");
        printf("|[2] Tambah Tugas Baru                |\n");
        printf("|[3] Tandai Tugas Selesai             |\n");
        printf("|[0] Kembali ke Menu Utama            |\n");
        printf("======================================\n");
        printf("Pilihan >> ");

        // Membaca pilihan pengguna
        scanf("%d", &pilihan);

        /*
        Switch-case digunakan untuk menjalankan
        fitur sesuai pilihan pengguna.
        */

        switch (pilihan) {

            case 1:
                /*
                Menampilkan seluruh daftar tugas.
                Perulangan for digunakan untuk membaca
                setiap data yang tersimpan dalam array.
                */

                // Memeriksa apakah daftar tugas kosong
                if (*jumlahTugas == 0) {
                    printf("Belum ada tugas!\n");
                } else {
                    printf("\n===== DAFTAR TUGAS =====\n");

                    // Membaca tugas satu per satu
                    for (i = 0; i < *jumlahTugas; i++) {

                        // Memeriksa status tugas
                        if (status[i] == 0) {
                            printf("%d. [ ] %s", i + 1,
                                   listTugas[i]);
                        } else {
                            printf("%d. [X] %s", i + 1,
                                   listTugas[i]);
                        }
                    }
                }
                break;

            case 2:
                /*
                Menambahkan tugas baru.
                Nama tugas dibaca menggunakan fgets().
                Status awal tugas adalah 0 (belum selesai).
                Jumlah tugas bertambah menggunakan pointer.
                */

                // Memeriksa apakah tempat penyimpanan masih tersedia
                if (*jumlahTugas < 5) {

                    // Mengambil karakter Enter yang tersisa dari scanf
                    getchar();

                    // Meminta pengguna memasukkan nama tugas
                    printf("Masukkan tugas baru: ");

                    // Membaca nama tugas dan menyimpannya ke array
                    fgets(listTugas[*jumlahTugas], 100, stdin);

                    // Mengatur status awal tugas menjadi belum selesai
                    status[*jumlahTugas] = 0;

                    // Menambah jumlah tugas sebanyak satu
                    (*jumlahTugas)++;

                    // Menampilkan pesan keberhasilan
                    printf("[+] Tugas berhasil ditambahkan!\n");
                    printf("(Total: %d tugas)\n", *jumlahTugas);
                    
                } else {
                    // Jika kapasitas array sudah penuh
                    printf("Daftar tugas sudah penuh!\n");
                }
                break;

            case 3:
                /*
                Menandai tugas yang sudah selesai.
                Pengguna memasukkan nomor tugas.
                Nomor dikurangi satu agar sesuai dengan
                indeks array yang dimulai dari 0.
                */

                // Memeriksa apakah sudah ada tugas
                if (*jumlahTugas == 0) {

                    printf("Belum ada tugas!\n");
                } else {
                    // Meminta nomor tugas yang ingin diselesaikan
                    printf("Pilih nomor tugas yang selesai (1-%d): ",
                           *jumlahTugas);
                    scanf("%d", &nomorTugas);

                    // Memeriksa apakah nomor tugas tersedia
                    if (nomorTugas >= 1 &&
                        nomorTugas <= *jumlahTugas) {

                        // Mengubah status tugas menjadi selesai
                        status[nomorTugas - 1] = 1;

                        // Menampilkan pesan keberhasilan
                        printf("[V] Tugas berhasil ditandai selesai!\n");
                    } else {
                        // Jika nomor tugas tidak tersedia
                        printf("Nomor tugas tidak valid!\n");
                    }
                }
                break;

            case 0:
                // Mengakhiri menu To-Do List
                printf("Kembali ke menu utama...\n");

                break;

            default:
                // Menangani pilihan yang tidak tersedia
                printf("Pilihan tidak valid!\n");
        }
    } while (pilihan != 0);
}
#endif