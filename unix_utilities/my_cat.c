#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

    if (argc == 1) {
        return 0;
    }

    char buf[1024];

    // Käydään annetut tiedostot läpi
    for (int i = 1; i < argc; i++) {

        FILE *fptr = fopen(argv[i], "r");

        if (fptr == NULL) {
            printf("my-cat: cannot open file\n");
            exit(1);
        }

        // Tulostetaan tiedoston sisältö
        while (fgets(buf, sizeof(buf), fptr) != NULL) {
            printf("%s", buf);
        }

        fclose(fptr);
    }

    return 0;
}