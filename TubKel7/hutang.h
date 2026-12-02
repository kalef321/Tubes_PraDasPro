#ifndef HUTANG_H
#define HUTANG_H

#include <stdio.h>

// Menyimpan informasi untuk satu catatan hutang atau piutang.
typedef struct {
    char nama[50];
    int jumlah;
    // Menentukan jenis catatan: 1 untuk hutang dan 2 untuk piutang.
    int tipe;
    // Menunjukkan apakah catatan sudah lunas: 1 lunas, 0 belum.
    int status;
} catatanHutang;

// Membuang sisa input sampai akhir baris.
void bersihkanInput(){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

// Meminta angka sampai nilainya berada pada rentang min sampai max.
int inputAngka(int min, int max){
    int nilai;
    while(scanf("%d", &nilai) != 1 || nilai < min || nilai > max){
        bersihkanInput();
        printf("[!] Masukkan angka %d - %d: ", min, max);
    }
    bersihkanInput();
    return nilai;
}

// Meminta nama sampai karakter pertamanya huruf.
void inputNama(char nama[]){
    scanf(" %49[^\n]", nama);
    bersihkanInput();
    while(!((nama[0] >= 'A' && nama[0] <= 'Z') || (nama[0] >= 'a' && nama[0] <= 'z'))){
        printf("[!] Nama harus diawali huruf: ");
        scanf(" %49[^\n]", nama);
        bersihkanInput();
    }
}

// Menjalankan menu pengelolaan hutang dan piutang sampai pengguna kembali.
void kelolaHutangPiutang(catatanHutang daftar[], int *jumlahCatatan){
    int pilihan;

    // Ulangi menu selama pengguna belum memilih untuk kembali.
    do{
        printf("\n+========================================+\n");
        printf("|          KELOLA HUTANG PIUTANG         |\n");
        printf("+========================================+\n");
        printf("|[1] Tambah Catatan Hutang/Piutang       |\n");
        printf("|[2] Lihat Daftar & Ringkasan Tanggungan |\n");
        printf("|[3] Tandai Lunas                        |\n");
        printf("|[0] Kembali ke Menu Utama               |\n");
        printf("+========================================+\n");
        printf("Pilihan Anda >> ");
        pilihan = inputAngka(0, 3);

        // Tambahkan catatan baru jika masih ada ruang penyimpanan.
        if(pilihan == 1){
            if(*jumlahCatatan >= 10){
                printf("\n[!] Kapasitas Penyimpanan Penuh (Maksimal 10 Catatan).\n");
            }else{
                printf("\n-----TAMBAH CATATAN BARU-----\n");
                printf("Nama\t:");
                inputNama(daftar[*jumlahCatatan].nama);
                printf("Nominal\t:");
                daftar[*jumlahCatatan].jumlah = inputAngka(1, 200000000);
                printf("Tipe (1 = Hutang, 2 = Piutang)\t:");
                daftar[*jumlahCatatan].tipe = inputAngka(1, 2);
                daftar[*jumlahCatatan].status = 0;
                // Perbarui jumlah setelah catatan berhasil diisi.
                (*jumlahCatatan)++;

                printf("\n[OK] Berhasil Menambahkan Catatan\n");
            }
        // Tampilkan semua catatan dan hitung total yang belum lunas.
        }else if(pilihan == 2){
            if(*jumlahCatatan == 0){
                printf("\n[!] Belum Ada Catatan Hutang Piutang\n");
            }else{
                int totalHutang = 0;
                int totalPiutang = 0;

                printf("\n+============================================+\n");
                printf("|           DAFTAR HUTANG PIUTANG            |\n");
                printf("+============================================+\n");
                printf("+--+---------------------------------------------------+---------+-------+------+\n");
                printf("|%-2s|%-51s|%-9s|%-7s|%-6s|\n", "No", "Nama", "Jumlah", "Tipe", "Status");
                printf("+--+---------------------------------------------------+---------+-------+------+\n");

                // Tampilkan setiap catatan dan kumpulkan total per jenis.
                for(int i = 0; i < *jumlahCatatan; i++){
                    char *labelTipe = (daftar[i].tipe == 1) ? "Hutang" : "Piutang";
                    char *labelStatus = (daftar[i].status == 1) ? "Lunas" : "Belum";

                    printf("|%-2d|%-51s|%-9d|%-7s|%-6s|\n", i+1, daftar[i].nama, daftar[i].jumlah, labelTipe, labelStatus);

                    // Catatan lunas tidak dimasukkan ke ringkasan tanggungan.
                    if(daftar[i].status == 0){
                        if(daftar[i].tipe == 1){
                            totalHutang += daftar[i].jumlah;
                        }else{
                            totalPiutang += daftar[i].jumlah;
                        }
                    }
                }
                printf("+--+---------------------------------------------------+---------+-------+------+\n");

                printf("\nRINGKASAN TANGGUNGAN (BELUM LUNAS)\n");
                printf("- Hutang Kamu ke Orang Lain\t: %d\n", totalHutang);
                printf("- Piutang Orang Lain ke Kamu\t: %d\n", totalPiutang);
                // Bandingkan total untuk menampilkan status tanggungan.
                if(totalHutang > totalPiutang){
                    printf("Status: Hutang lebih besar, jangan lupa dibayar yawww\n");
                }else if(totalHutang < totalPiutang){
                    printf("Status: Piutang lebih besar, jangan lupa ditagih yawww\n");
                }else{
                    printf("Status: Hutang dan Piutang Seimbang\n");
                }
            }
        // Tandai catatan yang dipilih sebagai lunas.
        }else if(pilihan == 3){
            if(*jumlahCatatan == 0){
                printf("\n[!] Tidak Ada Catatan Hutang Piutang\n");
            }else{
                printf("\nMasukkan Nomor Catatan yang Sudah Lunas (1 - %d): ", *jumlahCatatan);

                // Ubah nomor yang ditampilkan menjadi indeks array.
                int idx = inputAngka(1, *jumlahCatatan) - 1;

                if(daftar[idx].status == 1){
                    printf("\n[!] Catatan Tersebut Memang Sudah Lunas\n");
                }else{
                    daftar[idx].status = 1;
                    char *tipe = (daftar[idx].tipe == 1) ? "Hutang ke" : "Piutang dari";
                    printf("\n[OK] %s \"%s\" Rp %d Sudah Lunas!\n", tipe, daftar[idx].nama, daftar[idx].jumlah);
                }
            }
        }
    }while(pilihan != 0);
}
#endif