#define _GNU_SOURCE
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h> 
#include <stdlib.h>

int main(int argc, char *argv[]) {

    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    int count = 0;
    int capacity = 10;
    // tarkistin geeksforgeeks nettisivulta esimerkiksi
    // malloc ja realloc funktiot sekä olen käyttänyt paljon man pageja 
    // ulkoisten funktioiden opettelemiseen/muistelemiseen
    char **lines = malloc(capacity * sizeof(char *));

    if (lines == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }

    // ./reverse
    if (argc == 1) {
        while ((nread = getline(&line, &len, stdin)) != -1) {

            if (count == capacity) {
                capacity = capacity * 2;
                lines = realloc(lines, capacity * sizeof(char *)); 

                if (lines == NULL) {
                    fprintf(stderr, "malloc failed\n");
                    exit(1);
                }
            }

            char* line_copy = strdup(line);

            if (line_copy == NULL) {
                fprintf(stderr, "malloc failed\n");
                exit(1);
            }

            lines[count] = line_copy;
            count++;

        }

        for (int i = count -1; i >= 0; i--) {
            int pituus = strlen(lines[i]);

            if (pituus > 0 && lines[i][pituus - 1] == '\n') {
                printf("%s", lines[i]);
            } else {
                printf("%s\n", lines[i]);
            }
        }

    // ./reverse input.txt
    } else if (argc == 2) {

        FILE *input_file = fopen(argv[1], "r"); 

        if (input_file == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }

        while ((nread = getline(&line, &len, input_file)) != -1) {

            if (count == capacity) {
                capacity = capacity * 2;
                lines = realloc(lines, capacity * sizeof(char *)); 

                if (lines == NULL) {
                    fprintf(stderr, "malloc failed\n");
                    exit(1);
                }
            }

            char* line_copy = strdup(line);

            if (line_copy == NULL) {
                fprintf(stderr, "malloc failed\n");
                exit(1);
            }

            lines[count] = line_copy;
            count++;
        }

        for (int i = count -1; i >= 0; i--) {

            int pituus = strlen(lines[i]);

            if (pituus > 0 && lines[i][pituus - 1] == '\n') {
                printf("%s", lines[i]);
            } else {
                printf("%s\n", lines[i]);
            }
        }

        fclose(input_file);

    // ./reverse input.txt output.txt
    } else if (argc == 3) {
        // geeksforgeeks nettisivulta löysin hyviä esimerkkejä kuinka strcmp() funktiota käytetään
        if (strcmp(argv[1], argv[2]) == 0) {
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }

        FILE *input_file = fopen(argv[1], "r"); 

        if (input_file == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
        // getline() funktiosta löytyy man pagelta hyvin tietoa ja sieltä opin käyttämään sitä
        while ((nread = getline(&line, &len, input_file)) != -1) {

            if (count == capacity) {
                capacity = capacity * 2;
                lines = realloc(lines, capacity * sizeof(char *)); 

                if (lines == NULL) {
                    fprintf(stderr, "malloc failed\n");
                    exit(1);
                }
            }   
            // strdup() funktion toimintaa/miten käytetään katsoin sen omalta man pagelta
            char* line_copy = strdup(line);

            if (line_copy == NULL) {
                fprintf(stderr, "malloc failed\n");
                exit(1);
            }

            lines[count] = line_copy;
            count++;
        }

        FILE *output_file = fopen(argv[2], "w");

        if (output_file == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            exit(1);
        }

        for (int i = count -1; i >= 0; i--) {
            int pituus = strlen(lines[i]); 

            if (pituus > 0 && lines[i][pituus - 1] == '\n') {
                fprintf(output_file, "%s", lines[i]);
            } else {
                fprintf(output_file, "%s\n", lines[i]);
            }
        }

        fclose(input_file);
        fclose(output_file);
        
    } else {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    free(lines);
    free(line);

    return 0;
}