#include "kernel/stat.h"
#include "user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

#define FILENAME "long.txt"
#define BLOCK 150
#define BSIZE 512

void
meni() {
    printf("--help (-h) \n");
    printf("--output-file (-o)\n");
    printf("--blocks (-b)\n");
}

int poredjenjeNiza(char niz1[], char niz2[]) {
    int i = 0;
    while ((niz1[i] != '\0') && (niz1[i] == niz2[i])) {
        i++;
    }
    return niz1[i] - niz2[i];
}

int
main(int argc, char *argv[]) {
    char* filename = FILENAME;
    int broj_blokova = BLOCK;
    int fd;
    char blok[BSIZE];

    for (int i = 1; i < argc; i++) {
        if (poredjenjeNiza(argv[i], "--help") == 0 || poredjenjeNiza(argv[i], "-h") == 0) {
            meni();
            exit();
        } else if ((poredjenjeNiza(argv[i], "--output-file") == 0 || poredjenjeNiza(argv[i], "-o") == 0) && i + 1 < argc) {
            filename = argv[i + 1];
            i++;
        } else if ((poredjenjeNiza(argv[i], "--blocks") == 0 || poredjenjeNiza(argv[i], "-b") == 0) && i + 1 < argc) {
            broj_blokova = atoi(argv[i + 1]);
            i++;
        } else {
            printf("Nepoznata opcija\n");
            meni();
            exit();
        }
    }

    if ((fd = open(filename, O_CREATE | O_WRONLY)) < 0) {
        printf("Otvaranje %s neuspesno\n", filename);
        exit();
    }

    char slovo = 'a';

    for (int b = 0; b < broj_blokova; b++) {
        for (int j = 0; j < BSIZE; j++) {
            blok[j] = slovo;
            slovo++;
            if (slovo > 'z') {
                slovo = 'a';
            }
        }

        if (write(fd, blok, BSIZE) != BSIZE) {
            printf("Greška pri pisanju bloka %d\n", b);
            close(fd);
            exit();
        } else {
            printf("Writing block %d\n", b);
        }
    }

    close(fd);
    exit();
}
