#ifndef TODOLIST_H
#define TODOLIST_H

#include <stdio.h>

/*
 * ==========================================================
 * FUNGSI PEMBERSIH BUFFER
 * ==========================================================
 * Membersihkan karakter yang tersisa di dalam buffer
 * sampai menemukan Enter atau akhir file (EOF).
 */
void bersihkanBuffer(void) {
    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
        /* Buang karakter yang tersisa. */
    }
}

/*
 * ==========================================================
 * FUNGSI VALIDASI ANGKA
 * ==========================================================
 * Memastikan input hanya berisi angka 0-9 dan berada
 * dalam rentang batas bawah sampai batas atas.
 */
int bacaAngka(char pesan[], int batasBawah, int batasAtas) {
    char input[100];
    int angka;
    int i;
    int digit;
    int valid;

    do { 
        angka = 0;
        valid = 1;

        printf("%s", pesan);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return batasBawah;
        }

        /* Mencari posisi karakter Enter. */
        i = 0;
        while (input[i] != '\n' && input[i] != '\0') {
            i++;
        }

        /* Memeriksa apakah input terlalu panjang. */
        if (input[i] == '\0') {
            bersihkanBuffer();
            valid = 0;
        } else {
            /* Menolak input kosong. */
            if (i == 0) {
                valid = 0;
            }

            /* Memeriksa setiap karakter input. */
            for (i = 0; input[i] != '\n' && input[i] != '\0'; i++) {
                /* Hanya menerima karakter angka 0 sampai 9. */
                if (input[i] < '0' || input[i] > '9') {
                    valid = 0;
                    break;
                }

                digit = input[i] - '0';

                /* Mencegah nilai angka melebihi batas atas. */
                if (angka > batasAtas / 10 ||
                    (angka == batasAtas / 10 &&
                     digit > batasAtas % 10)) {
                    valid = 0;
                    break;
                }

                angka = angka * 10 + digit;
            }
        }

        /* Memeriksa apakah angka berada dalam rentang. */
        if (valid == 0 || angka < batasBawah || angka > batasAtas) {
            printf(
                "Input tidak valid! Masukkan angka %d-%d.\n",
                batasBawah,
                batasAtas
            );
        }

    } while (valid == 0 || angka < batasBawah || angka > batasAtas);

    return angka;
}

/*
 * ==========================================================
 * FUNGSI VALIDASI NAMA TUGAS
 * ==========================================================
 * Memeriksa apakah nama tugas hanya berisi spasi,
 * tab, atau karakter kosong.
 */
int namaKosong(char nama[]) {
    int i = 0;

    while (nama[i] != '\0') {
        if (nama[i] != ' ' &&
            nama[i] != '\t' &&
            nama[i] != '\n' &&
            nama[i] != '\r') {
            return 0;
        }

        i++;
    }

    return 1;
}

/*
 * ==========================================================
 * FUNGSI MENGHITUNG JUMLAH KATA
 * ==========================================================
 * Menghitung kata berdasarkan pemisah spasi atau tab.
 * Spasi berulang tidak dihitung sebagai kata tambahan.
 */
int hitungKata(char nama[]) {
    int i = 0;
    int jumlahKata = 0;
    int diDalamKata = 0;

    while (nama[i] != '\0') {
        if (nama[i] != ' ' && nama[i] != '\t') {
            if (diDalamKata == 0) {
                jumlahKata++;
                diDalamKata = 1;
            }
        } else {
            diDalamKata = 0;
        }

        i++;
    }

    return jumlahKata;
}

/*
 * ==========================================================
 * FUNGSI 2: TO-DO LIST ANAK KOST
 * ==========================================================
 * Fitur:
 * 1. Melihat daftar tugas.
 * 2. Menambahkan tugas baru.
 * 3. Menandai tugas selesai.
 * 0. Kembali ke menu utama.
 */
void toDoList(char listTugas[5][100], int *status, int *jumlahTugas) {
    int pilihan;
    int i;
    int nomorTugas;
    int kosong;
    int jumlahKata;

    do {
        /* Menampilkan menu To-Do List. */
        printf("\n+===================================+\n");
        printf("|       TO-DO LIST ANAK KOST        |\n");
        printf("+===================================+\n");
        printf("| [1] Lihat Daftar Tugas            |\n");
        printf("| [2] Tambah Tugas Baru             |\n");
        printf("| [3] Tandai Tugas Selesai          |\n");
        printf("| [0] Kembali ke Menu Utama         |\n");
        printf("+===================================+\n");

        /* Membaca pilihan menu dari pengguna. */
        pilihan = bacaAngka("Pilihan >> ", 0, 3);

        switch (pilihan) {
            case 1:
                /* Memeriksa apakah daftar tugas masih kosong. */
                if (*jumlahTugas == 0) {
                    printf("Belum ada tugas!\n");
                } else {
                    printf("\n===== DAFTAR TUGAS =====\n");

                    /* Menampilkan seluruh tugas yang tersimpan. */
                    for (i = 0; i < *jumlahTugas; i++) {
                        if (status[i] == 0) {
                            printf("%d. [ ] %s\n", i + 1, listTugas[i]);
                        } else {
                            printf("%d. [X] %s\n", i + 1, listTugas[i]);
                        }
                    }
                }
                break;

            case 2:
                /* Memeriksa apakah kapasitas daftar masih tersedia. */
                if (*jumlahTugas < 5) {
                    do {
                        kosong = 0;
                        printf("Masukkan tugas baru: ");

                        /* Membaca nama tugas dari pengguna. */
                        if (fgets(
                                listTugas[*jumlahTugas],
                                sizeof(listTugas[*jumlahTugas]),
                                stdin
                            ) == NULL) {
                            printf("Input gagal dibaca!\n");
                            return;
                        }

                        /* Mencari posisi karakter Enter. */
                        i = 0;
                        while (listTugas[*jumlahTugas][i] != '\n' &&
                               listTugas[*jumlahTugas][i] != '\0') {
                            i++;
                        }

                        /* Menangani input yang melebihi kapasitas buffer. */
                        if (listTugas[*jumlahTugas][i] == '\0') {
                            bersihkanBuffer();
                            kosong = 1;
                            printf("Input terlalu panjang!\n");
                        } else {
                            /* Menghapus karakter Enter dari nama tugas. */
                            listTugas[*jumlahTugas][i] = '\0';

                            /* Menolak nama tugas yang kosong atau spasi saja. */
                            if (namaKosong(listTugas[*jumlahTugas]) == 1) {
                                kosong = 1;
                                printf("Nama tugas tidak boleh kosong!\n");
                            } else {
                                /* Menghitung jumlah kata dalam nama tugas. */
                                jumlahKata = hitungKata(listTugas[*jumlahTugas]);

                                /* Nama tugas harus terdiri dari minimal 2 kata. */
                                if (jumlahKata < 2) {
                                    kosong = 1;
                                    printf("Tugas apa woy? Masukkan tugas minimal 2 kata!\n");
                                }
                            }
                        }
                    } while (kosong == 1);

                    /* Mengatur status awal tugas sebagai belum selesai. */
                    status[*jumlahTugas] = 0;

                    /* Menambah jumlah tugas yang tersimpan. */
                    (*jumlahTugas)++;

                    printf("[+] Tugas berhasil ditambahkan!\n");
                    printf("(Total: %d tugas)\n", *jumlahTugas);
                } else {
                    printf("Daftar tugas sudah penuh!\n");
                }
                break;

            case 3:
                /* Memeriksa apakah ada tugas yang dapat ditandai selesai. */
                if (*jumlahTugas == 0) {
                    printf("Belum ada tugas!\n");
                } else {
                    /* Meminta nomor tugas yang ingin diselesaikan. */
                    nomorTugas = bacaAngka(
                        "Pilih nomor tugas yang selesai: ",
                        1,
                        *jumlahTugas
                    );

                    /* Mengubah status tugas menjadi selesai. */
                    status[nomorTugas - 1] = 1;
                    printf("[V] Tugas berhasil ditandai selesai!\n");
                }
                break;

            case 0:
                printf("Kembali ke menu utama\n");
                break;
        }
    } while (pilihan != 0);
}

#endif /* TODOLIST_H */