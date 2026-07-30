#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("my-grep: searchterm [file ...]\n");
        exit(1);
    }

    char *termi = argv[1];

    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    // Ilman tiedostoa luetaan käyttäjän syöte
    if (argc == 2) {

        while ((nread = getline(&line, &len, stdin)) != -1) {
            if (strstr(line, termi) != NULL) {
                printf("%s", line);
            }
        }

    // Muuten käydään annetut tiedostot läpi
    } else {

        for (int i = 2; i < argc; i++) {

            FILE *fp = fopen(argv[i], "r");

            if (fp == NULL) {
                printf("my-grep: cannot open file\n");
                exit(1);
            }

            // Tulostetaan hakusanan sisältävät rivit
            while ((nread = getline(&line, &len, fp)) != -1) {
                if (strstr(line, termi) != NULL) {
                    printf("%s", line);
                }
            }

            fclose(fp);
        }
    }

    free(line);

    return 0;
}