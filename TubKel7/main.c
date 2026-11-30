#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "hutang.h"
#include "rekomendasi.h"
#include "keuangan.h"
#include "todolist.h"

int main() {
    srand(time(0));

    char nama[100], nim[20], jurusan[50];
    float UangSaku;
    int opsi;

    catatanHutang daftar[10];
    int jumlahCatatan = 0;

    /* Variabel pendukung untuk fitur keuangan */
    float pengeluaran[50];
    float totalPengeluaran = 0;
    int jumlahPengeluaran = 0;

    /* Variabel pendukung untuk fitur To-Do List (INI YANG TADI KURANG) */
    char listTugas[5][100];
    int status[5] = {0};
    int jumlahTugas = 0;

    printf("+==========================================+\n");
    printf("|        PROGRAM SURVIVE ANAK KOST         |\n");
    printf("+==========================================+\n");

    printf("Nama                 : ");
    scanf(" %[^\n]", nama);
    printf("NIM                  : ");
    scanf("%s", nim);
    printf("Jurusan              : ");
    scanf(" %[^\n]", jurusan);
    printf("Uang Saku per-Minggu : ");
    scanf("%f", &UangSaku);

    do {
        printf("\n+==========================================+\n");
        printf("|              DATA ANAK KOST              |\n");
        printf("+==========================================+\n");
        printf("| Nama     : %-29s |\n", nama);
        printf("| NIM      : %-29s |\n", nim);
        printf("| Jurusan  : %-29s |\n", jurusan);
        printf("| Uang Saku: Rp %-26.0f |\n", UangSaku);
        
        if (UangSaku >= 300000) {
            printf("| Status   : [CURIGA ANAK MANDIRI]         |\n");
        } else if (UangSaku >= 100000) {
            printf("| Status   : [MASIH SANGGUP BERTAHAN]      |\n");
        } else {
            printf("| Status   : [LAMBUNG AMAN BOSS]           |\n");
        }
        printf("+==========================================+\n");

        printf("\n+==========================================+\n");
        printf("|           MENU UTAMA ANAK KOST           |\n");
        printf("+==========================================+\n");
        printf("| [1] Kelola Hutang Piutang                |\n");
        printf("| [2] Rekomendasi Makanan                  |\n");
        printf("| [3] Kelola Keuangan Mingguan             |\n");
        printf("| [4] To-Do List                           |\n");
        printf("| [0] Keluar                               |\n");
        printf("+==========================================+\n");
        printf("Pilihan Anda >> ");
        scanf("%d", &opsi);

        switch (opsi) {
            case 1:
                kelolaHutangPiutang(daftar, &jumlahCatatan);
                break;
            case 2:
                rekomendasiMakanan(UangSaku);
                break;
            case 3:
                kelolaKeuangan(&UangSaku, pengeluaran, &totalPengeluaran);
                break;
            case 4:
                toDoList(listTugas, status, &jumlahTugas);
                break;
            case 0:
                printf("\n[!] Terima Kasih Telah Menggunakan Program Ini.\n");
                break;
            default:
                printf("\n[!] Pilihan Tidak Valid. Silakan Coba Lagi.\n");
                break;
        }

    } while (opsi != 0);

    return 0;
}