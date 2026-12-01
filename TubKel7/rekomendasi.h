#ifndef REKOMENDASI_H
#define REKOMENDASI_H

#include <stdio.h>
#include <stdlib.h>

void rekomendasiMakanan(float saldosaatini) {
    char menuHemat[5][30] = {
        "Nasi Goreng",
        "Mie Goreng",
        "Ayam Geprek",
        "Bakso",
        "Sate"
    };

    printf("\n==========================================\n");
    printf("|     REKOMENDASI SURVIVAL ANAK KOST     |\n");
    printf("==========================================\n");
    printf("Saldo saat ini: Rp %.2f\n\n", saldosaatini);

    printf("Rekomendasi makanan untuk Anda:\n");
    if (saldosaatini > 500000) {
        printf("- Cafe atau restoran mewah\n");
        printf("- Sushi / Ramen\n");
        printf("Status: Orkay nie boss!\n");
    } 
    else if (saldosaatini >= 100000 && saldosaatini <= 500000) {
        printf("- Nasi Padang\n");
        printf("- Ayam Geprek\n");
        printf("- Bakso / Mie Ayam\n");
        printf("Status: Masih aman terkendali.\n");
    } 
    else if (saldosaatini >= 30000 && saldosaatini < 100000) {
        printf("- Nasi Goreng\n");
        printf("- Warteg hemat\n");
        printf("- Pecel Lele\n");
        printf("Status: Mulai berhemat.\n");
    } 
    else if(saldosaatini<=0){
        printf("Saldo anda habis/minus, silahkan isi saldo terlebih dahulu.\n");
    }
    else {
        printf("- Mie Instan\n");
        printf("- Telur Rebus\n");
        printf("- Angkringan\n");
        printf("Status: Mode survival ON!\n");
    }

    int randomIndex = rand() % 5;
    printf("\nGACHA MENU HARI INI:\n");
    printf("==========================================\n");
    printf("| Menu Acak : %-26s |\n", menuHemat[randomIndex]);
    printf("==========================================\n");
    printf("Selamat menikmati menu rekomendasi hari ini!\n");
}

#endif