#include "kernel/stat.h"
#include "user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

void meni() {

    printf("--help (-h)           Prikazuje ovaj meni\n");
    printf("--decrypt-all (-a)    Dekriptuje sve enkriptovane fajlove u trenutnom direktorijumu\n");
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
        meni();
        exit();
    }

    if (poredjenjeNiza(argv[1], "--help") == 0 || poredjenjeNiza(argv[1], "-h") == 0) {
        meni();
        exit();
    }

    if (poredjenjeNiza(argv[1], "--decrypt-all") == 0 || poredjenjeNiza(argv[1], "-a") == 0) {
        char buf[512];
        int fd = open(".", O_RDONLY);
        if (fd < 0) {
            printf("Ne mogu da otvorim trenutni direktorijum\n");
            exit();
        }

        struct stat st;
        while (read(fd, buf, sizeof(buf)) > 0) {
            struct dirent *de = (struct dirent *)buf;
            for (int i = 0; i < sizeof(buf)/sizeof(struct dirent); i++, de++) {
                if (de->inum == 0)
                    continue;
                int ffd = open(de->name, O_RDWR);
                if (ffd < 0)
                    continue;

                int ret = decr(ffd);
                if (ret == 0) {
                    printf("Dekriptovan: %s\n", de->name);
                }
                close(ffd);
            }
        }
        close(fd);
        exit();
    }

    for (int i = 1; i < argc; i++) {
        if (poredjenjeNiza(argv[i], "--help") == 0 || poredjenjeNiza(argv[i], "-h") == 0) {
            meni();
            exit();
        }

        int fd = open(argv[i], O_RDWR);
        if (fd < 0) {
            printf("Ne mogu da otvorim fajl %s\n", argv[i]);
            continue;
        }

        int ret = decr(fd);
        if (ret == -1) {
            printf("Kljuc nije postavljen za %s\n", argv[i]);
        } else if (ret == -2) {
            printf("Ne moze da se dekriptuje uredjaj: %s\n", argv[i]);
        } else if (ret == -3) {
            printf("Fajl nije enkriptovan: %s\n", argv[i]);
        } else if (ret == 0) {
            printf("Uspesno dekriptovan fajl: %s\n", argv[i]);
        }
        close(fd);
    }

    exit();
}


