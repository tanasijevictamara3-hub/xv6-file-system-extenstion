#include "kernel/stat.h"
#include "user.h"
#include "kernel/fs.h"



void help() {

    printf("  --help     (-h) \n");
    printf("  --secret   (-s) \n");
}

int poredjenjeNiza(char niz1[], char niz2[]) {
    int i = 0;
    while ((niz1[i] != '\0') && (niz1[i] == niz2[i])) {
        i++;
    }
    return niz1[i] - niz2[i];
}

int
main(int argc, char *argv[])
{
    if(argc < 2){
        printf("Nema dovoljno argumenata\n");
        help();
        exit();
    }

    if(poredjenjeNiza(argv[1], "--help") == 0 || poredjenjeNiza(argv[1], "-h") == 0){
        help();
        exit();
    }

    if(poredjenjeNiza(argv[1], "--secret") == 0 || poredjenjeNiza(argv[1], "-s") == 0){
        char buffer[16];
        int len;

        printf("Unesite kljuc : ");
        setecho(0); 
        len = read(0, buffer, sizeof(buffer));
        setecho(1); 
        printf("\n");

        
        if(len > 0 && buffer[len-1] == '\n')
            buffer[len-1] = '\0';

        int kljuc = atoi(buffer);
        if(setkey(kljuc) < 0){
            printf("Greska prilikom postavljanja kljuca\n");
            exit();
        }

        printf("Kljuc je postavljen \n");
        exit();
    }

    
    int kljuc = atoi(argv[1]);
    if(setkey(kljuc) < 0){
        printf("Greska prilikom postavljanja kljuca\n");
        exit();
    }

    printf("Kljuc je postavljen %d \n", kljuc);
    exit();
}
