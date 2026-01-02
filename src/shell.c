#include "shell.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

void adish_loop() {
    int status = 1;
    char* line = NULL;
    char** args = NULL;

    do {
        printf("%s", ADISH_PROMPT);
        line = adish_read_line();
        args = adish_split_line(line);
        // status = adish_execute(args);

        free(line);
        free(args);

        break;  // temporary

    } while (status);
}

char* adish_read_line() {
    char* line = NULL;
    size_t buffer_size = 0;

    if (getline(&line, &buffer_size, stdin) == -1) {
        // either error or EOF
        if (feof(stdin)) {
            exit(EXIT_SUCCESS);
        } else {
            perror("Error occured while reading line!");
            exit(EXIT_FAILURE);
        }
    }

    return line;
}

char** adish_split_line(char* line) {
    int position = 0;
    int buffer_size = ADISH_TOKEN_BUFFER_SIZE;
    char* arg = NULL;
    char** args = malloc(buffer_size * sizeof(char*));

    if (!args) {
        perror("adish: memory allocation for args failed!");
        exit(EXIT_FAILURE);
    }

    arg = strtok(line, ADISH_TOKEN_DELIM);
    while (arg != NULL) {
        args[position++] = arg;

        // increase allocated memory
        if (position >= buffer_size) {
            buffer_size += ADISH_TOKEN_BUFFER_SIZE;
            args = realloc(args, buffer_size * sizeof(char*));
            if (!args) {
                perror("adish: memory reallocation for args failed!");
                exit(EXIT_FAILURE);
            }
        }

        arg = strtok(NULL, ADISH_TOKEN_DELIM);
    }

    args[position] = arg;  // arg is NULL here
    return args;
}
