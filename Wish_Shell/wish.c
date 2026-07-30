#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

void errorfunc() {
    char error_message[30] = "An error has occurred\n";
    write(STDERR_FILENO, error_message, strlen(error_message));
}

int main(int argc, char *argv[]) {

    FILE* fptr;

    char directory[10][100] = {"/bin"};
    int directory_amount = 1;

    // Jos tiedosto annettiin, komennot luetaan siitä
    if (argc == 2) {
        fptr = fopen(argv[1], "r");

        if (fptr == NULL) {
            errorfunc();
            return 1;
        }
    }
    
    // Luetaan ja ajetaan yksi rivi kerrallaan
    while (1) {

        char *command = NULL;
        size_t size = 0;
        pid_t pidit[100];
        int pid_amount = 0;


        // Luetaan käyttäjän kirjoittama komento
        if (argc == 1) {

            printf("wish> ");
            int read_line = getline(&command, &size, stdin);

            if (read_line == -1) {
                exit(0);
            }

        // Luetaan komento tiedostosta
        } else if (argc == 2) {

            int read_line = getline(&command, &size, fptr);

            if (read_line == -1) {
                exit(0);
            }

        // Liian monta argumenttia
        } else {
            errorfunc();
            exit(1);
        }

            // Erotellaan samalla rivillä olevat komennot
            for (char *subline = strtok(command, "&"); subline != NULL; subline = strtok(NULL, "&")) {
            char *args[100] = {};
            int i = 0;

            // Lisätään välit >-merkin ympärille
            char expanded[1024];
            int e = 0;
            for (int c = 0; subline[c] != '\0' && e < (int)sizeof(expanded) - 3; c++) {
                if (subline[c] == '>') {
                    expanded[e++] = ' ';
                    expanded[e++] = '>';
                    expanded[e++] = ' ';
                } else {
                    expanded[e++] = subline[c];
                }
            }
            expanded[e] = '\0';

            char *saveslot;
            char *word = strtok_r(expanded, " \t\n", &saveslot);

            // Kerätään komennon osat taulukkoon
            while(word != NULL) {
                args[i] = word;
                word = strtok_r(NULL, " \t\n", &saveslot);
                i++;
            }

            char *redirect_file = NULL;
            int counter = 0;
            int counter2 = 0;

            int word_count = 0;
            int gt_count = 0;

            // Tarkistetaan tiedostoon kirjoittaminen
            for (int m = 0; m < i; m++) {
                if (strcmp(args[m], ">") == 0) {
                    redirect_file = args[m+1];

                    if (redirect_file == NULL) {
                        counter2++;
                    }

                    if (args[m+2] != 0) {
                        counter2++;
                    }

                    args[m] = NULL;
                    counter++;
                }
            }

            if (counter2 >= 1) {
                word_count = 1;
            }

            if (counter >= 2) {
                gt_count = 1;
            }

            if (gt_count == 1) {
                errorfunc();
                continue;
            }

            if (word_count == 1) {
                errorfunc();
                continue;
            }

            // Tyhjä komento ohitetaan
            if (args[0] == NULL) {
                if (counter > 0) {
                    errorfunc();
                }
                continue;
            }

            // Suljetaan ohjelma
            if (strcmp(args[0], "exit") == 0) {
                if (args[1] != NULL) {
                    errorfunc();
                    continue;
                } else {
                    exit(0);
                }
            }

            // Vaihdetaan kansiota
            if (strcmp(args[0], "cd") == 0) {
                if (args[1] != NULL && args[2] == NULL) {
                    int tulos = chdir(args[1]);
                    if (tulos == -1) {
                        errorfunc();
                        continue;
                    }
                    continue;
                } else {
                   errorfunc();
                    continue;
                }
            }

            // Tallennetaan uudet hakemistot
            if (strcmp(args[0], "path") == 0) {
                int k = 1;

                while (k <= 10 && args[k] != NULL) {
                    strcpy(directory[k - 1], args[k]);
                    k++;
                }

                if (args[k] != NULL) {
                    errorfunc();
                    continue;
                }

                directory_amount = k - 1;
                continue;
            }


            // Etsitään komento annetuista hakemistoista
            char path[100];
            int loytyi = 0;

            for (int j = 0; j < directory_amount; j++) {
                strcpy(path, directory[j]);
                strcat(path, "/");
                strcat(path, args[0]);

                if (access(path, X_OK) == 0) {
                    loytyi = 1;
                    break;
                }
            }

            if (loytyi == 0) {
                errorfunc();
                continue;
            }

            // Luodaan uusi prosessi komentoa varten
            pid_t pid = fork();

            if (pid < 0) {
                errorfunc();
                exit(1);
            } else if (pid == 0) {

                // Kirjoitetaan tulos tiedostoon tarvittaessa
                if (redirect_file != NULL) {
                    FILE *output = fopen(redirect_file, "w");

                    if (output == NULL) {
                        errorfunc();
                        exit(1);
                    }

                    int fd = fileno(output);
                    dup2(fd, STDOUT_FILENO);
                    dup2(fd, STDERR_FILENO);
                }

                // Ajetaan komento
                int variable = execv(path, args);

                if (variable == -1) {
                    errorfunc();
                    exit(1);
                }
            } else {

                // Tallennetaan prosessin numero
                pidit[pid_amount] = pid;
                pid_amount++;
            }
        }

        // Odotetaan, että kaikki komennot valmistuvat
        for (int n = 0; n < pid_amount; n++) {
            waitpid(pidit[n], NULL, 0);
        }
    }

    return 0;
}