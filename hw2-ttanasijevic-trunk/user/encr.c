#include "kernel/stat.h"
#include "user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

void help() {
    printf("  --help        (-h)\n");
}

int poredjenjeNiza(char niz1[], char niz2[]) {
    int i = 0;
    while ((niz1[i] != '\0') && (niz1[i] == niz2[i])) {
        i++;
    }
    return niz1[i] - niz2[i];
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        help();
        exit();
    }

    if (poredjenjeNiza(argv[1], "--help") == 0 || poredjenjeNiza(argv[1], "-h") == 0) {
        help();
        exit();
    } 

    for (int i = 1; i < argc; i++) {
        int fd = open(argv[i], O_RDWR);
        if (fd < 0) {
            printf("Ne mogu da otvorim fajl: %s\n", argv[i]);
            continue;
        }

        int ret = encr(fd);
        if (ret == -1) {
            printf(" Kljuc nije postavljen\n");
        } else if (ret == -2) {
            printf(" Fajl je T_DEV tipa\n");
        } else if (ret == -3) {
            printf("Fajl %s je vec enkriptovan\n", argv[i]);
        } else {
            printf("Uspesno enkriptovan fajl: %s\n", argv[i]);
        }

        close(fd);
    }

    exit();
}
