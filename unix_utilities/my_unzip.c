#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

    if (argc == 1) {
        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    // Käydään pakatut tiedostot läpi
    for (int i = 1; i < argc; i++) {

        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL) {
            exit(1);
        }

        int maara;
        char merkki;

        // Luetaan määrä ja sen jälkeen merkki
        while (fread(&maara, sizeof(int), 1, fp) == 1) {

            fread(&merkki, sizeof(char), 1, fp);

            for (int j = 0; j < maara; j++) {
                printf("%c", merkki);
            }
        }

        fclose(fp);
    }

    return 0;
}