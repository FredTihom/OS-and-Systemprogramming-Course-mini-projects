#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

    if (argc == 1) {
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    int edellinen = -1;
    int maara = 0;

    // Käydään annetut tiedostot läpi
    for (int i = 1; i < argc; i++) {

        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL) {
            exit(1);
        }

        int c;

        // Lasketaan peräkkäiset samat merkit
        while ((c = fgetc(fp)) != EOF) {

            if (maara == 0) {
                edellinen = c;
                maara = 1;

            } else if (c == edellinen) {
                maara++;

            } else {
                fwrite(&maara, sizeof(int), 1, stdout);
                fputc(edellinen, stdout);
                edellinen = c;
                maara = 1;
            }
        }

        fclose(fp);
    }

    // Kirjoitetaan viimeinen merkki ja sen määrä
    if (maara > 0) {
        fwrite(&maara, sizeof(int), 1, stdout);
        fputc(edellinen, stdout);
    }

    return 0;
}