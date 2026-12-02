// Library standar input-output (printf, scanf, getchar).
#include <stdio.h>

// Menghubungkan semua file header fitur dan penyimpanan data.
#include "hutang.h"
#include "rekomendasi.h"
#include "keuangan.h"
#include "todolist.h"
#include "file_data.h"

// Meminta input biodata awal sesi dengan validasi nama, NIM 9 digit, jurusan, dan uang saku.
void inputBiodataAnakKost(char nama[], char nim[], char jurusan[], float *UangSaku) {
    char cekEnter;
    printf("\n--- INPUT BIODATA ANAK KOST ---\n");

    // Validasi nama: wajib huruf & spasi saja (menolak angka/simbol seperti 1q atau q2) dan tidak boleh spasi kosong.
    while (1) {
        int valid = 1, adaHuruf = 0;
        printf("Nama                 : ");
        scanf(" %99[^\n]", nama);
        while (getchar() != '\n');
        for (int i = 0; nama[i] != '\0'; i++) {
            char c = nama[i];
            if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
                adaHuruf = 1;
            } else if (c != ' ') {
                valid = 0;
            }
        }
        if (valid && adaHuruf) break;
        printf("[!] Nama wajib berupa huruf saja tanpa angka atau simbol!\n");
    }

    // Validasi NIM: cek karakter harus angka ('0'-'9') sekaligus hitung panjangnya wajib 9 digit tanpa strlen.
    while (1) {
        int valid = 1, panjang = 0;
        printf("NIM (9 Angka)        : ");
        scanf(" %19[^\n]", nim);
        while (getchar() != '\n');
        for (panjang = 0; nim[panjang] != '\0'; panjang++) {
            if (nim[panjang] < '0' || nim[panjang] > '9') valid = 0;
        }
        if (panjang != 9) valid = 0;
        if (valid) break;
        printf("[!] NIM wajib angka saja dan harus 9 digit!\n");
    }

    // Validasi jurusan: wajib huruf dan spasi saja.
    while (1) {
        int valid = 1, adaHuruf = 0;
        printf("Jurusan              : ");
        scanf(" %49[^\n]", jurusan);
        while (getchar() != '\n');
        for (int i = 0; jurusan[i] != '\0'; i++) {
            char c = jurusan[i];
            if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
                adaHuruf = 1;
            } else if (c != ' ') {
                valid = 0;
            }
        }
        if (valid && adaHuruf) break;
        printf("[!] Jurusan wajib berupa huruf saja!\n");
    }

   // Validasi uang saku: wajib angka murni >= 0 (pakai pointer *UangSaku agar tersimpan ke main).
    while (1) {
        printf("Uang Saku per-Minggu : ");
        if (scanf("%f%c", UangSaku, &cekEnter) == 2 && cekEnter == '\n' && *UangSaku >= 0) break;
        while (getchar() != '\n');
        printf("[!] Uang saku wajib angka saja tanpa huruf!\n");
    }
}

// Menampilkan kartu profil mahasiswa dan status kondisi sisa uang saku.
void tampilkanProfil(char nama[], char nim[], char jurusan[], float UangSaku) {
    printf("\n+==========================================+\n");
    printf("|              DATA ANAK KOST              |\n");
    printf("+==========================================+\n");
    printf("| Nama     : %-29s |\n", nama);
    printf("| NIM      : %-29s |\n", nim);
    printf("| Jurusan  : %-29s |\n", jurusan);
    printf("| Uang Saku: Rp %-26.0f |\n", UangSaku);
    
    // Menentukan status keuangan anak kost berdasarkan sisa saldo.
    if (UangSaku >= 300000)      printf("| Status   : [LAMBUNG AMAN BOSS]           |\n");
    else if (UangSaku >= 100000) printf("| Status   : [MASIH SANGGUP BERTAHAN]      |\n");
    else                         printf("| Status   : [CURIGA ANAK MANDIRI]         |\n");
    printf("+==========================================+\n");
}

// Alur utama program: muat data lama -> isi biodata -> loop menu -> simpan & keluar.
int main() {
    char nama[100], nim[20], jurusan[50], cekEnter;
    float UangSaku = 0, pengeluaran[50] = {0}, totalPengeluaran = 0;
    int opsi, jumlahCatatan = 0, jumlahTugas = 0, status[5] = {0};
    catatanHutang daftar[10];
    char listTugas[5][100];

    // Muat data hutang & to-do list lama dari data_kost.txt saat program dibuka.
    muatDataKost(daftar, &jumlahCatatan, listTugas, status, &jumlahTugas);

    printf("+==========================================+\n");
    printf("|        PROGRAM SURVIVE ANAK KOST         |\n");
    printf("+==========================================+\n");
    if (jumlahCatatan > 0 || jumlahTugas > 0) {
        printf("[i] Data tersimpan dimuat: %d Catatan Hutang, %d Tugas.\n", jumlahCatatan, jumlahTugas);
    }

    // Panggil input biodata awal sesi.
    inputBiodataAnakKost(nama, nim, jurusan, &UangSaku);

    // Loop menu utama sampai user memilih 0.
    do {
        tampilkanProfil(nama, nim, jurusan, UangSaku);

        printf("\n+==========================================+\n");
        printf("|           MENU UTAMA ANAK KOST           |\n");
        printf("+==========================================+\n");
        printf("| [1] Kelola Hutang Piutang                |\n");
        printf("| [2] Rekomendasi Makanan                  |\n");
        printf("| [3] Kelola Keuangan Mingguan             |\n");
        printf("| [4] To-Do List                           |\n");
        printf("| [5] Ekspor Laporan Keuangan (.txt)       |\n");
        printf("| [0] Simpan & Keluar                      |\n");
        printf("+==========================================+\n");
        printf("Pilihan Anda >> ");

        // Cek input menu wajib angka diikuti Enter.
        if (scanf("%d%c", &opsi, &cekEnter) != 2 || cekEnter != '\n') {
            while (getchar() != '\n');
            opsi = -1;
        }

        // Arahkan menu ke fungsi header masing-masing.
        switch (opsi) {
            case 1:
                // Kelola daftar hutang-piutang (struct array & pointer jumlahCatatan).
                kelolaHutangPiutang(daftar, &jumlahCatatan);
                break;
            case 2:
                // Rekomendasi makanan berdasarkan sisa saldo (pass by value).
                rekomendasiMakanan(UangSaku);
                break;
            case 3:
                // Kelola pengeluaran 7 hari & potong UangSaku lewat pointer.
                kelolaKeuangan(&UangSaku, pengeluaran, &totalPengeluaran);
                break;
            case 4:
                // Kelola to-do list tugas (array 2D & pointer jumlahTugas).
                toDoList(listTugas, status, &jumlahTugas);
                break;
            case 5:
                // Cetak rekap keuangan ke file laporan_keuangan.txt.
                eksporLaporanTxt(nama, nim, totalPengeluaran, UangSaku, pengeluaran);
                break;
            case 0:
                // Simpan perubahan hutang & tugas ke data_kost.txt sebelum keluar.
                simpanDataKost(daftar, jumlahCatatan, listTugas, status, jumlahTugas);
                printf("[!] Terima Kasih Telah Menggunakan Program Ini.\n");
                break;
            default:
                printf("\n[!] Pilihan Tidak Valid! Masukkan angka 0 - 5 saja.\n");
                break;
        }
    } while (opsi != 0);

    return 0;
}