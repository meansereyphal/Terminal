#include "commands.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <sys/stat.h>

typedef struct {
    char** pointer;
    int size;
    int count;
    double multiplier;
} darray;


char** parse_args(char *args) {
    darray args_list;
    args_list.size = 5;
    args_list.count = 0;
    args_list.multiplier = 1.5;
    args_list.pointer = malloc(args_list.size * sizeof(char*));
    printf("args location: %p\n", args_list.pointer);

    char* currarg = strtok(NULL, " \n\0\t\r");
    while (currarg != NULL) {
        if (args_list.count == args_list.size) {
            args_list.size *= args_list.multiplier;
            args_list.pointer = realloc(args_list.pointer, args_list.size * sizeof(char*));
        }
        args_list.pointer[args_list.count] = currarg;
        args_list.count++;
        printf("arg: %s\n", args_list.pointer[args_list.count - 1]);
        currarg = strtok(NULL, " \n\0\t\r");
    }
    

    return args_list.pointer;
}




void help(char *args) {
    printf("Available commands:\n");
    for (int i = 0; i < total_commands; i++) {
        printf(" %s: %s\n", commands_list[i].name, commands_list[i].des);
    }
    return;
}

void openfile(char *args) {
    struct stat info;
    char* mode = NULL;
    char** parsed_args = parse_args(args);
    if (_access(parsed_args[0], 0) == -1) {
        printf("This directory does not exist: %s\n", parsed_args[0]);
    }
    if (stat(parsed_args[0], &info) != 0) {
        printf("Error getting file information: %s\n", parsed_args[0]);
    } else if (info.st_mode & S_IFDIR) {
        printf("This is a directory, not a file: %s\n", parsed_args[0]);
        return;
    } else if (info.st_mode & S_IFREG) {
        printf("This is a regular file: %s\n", parsed_args[0]);
    } else {
        printf("This is not a regular file or directory: %s\n", parsed_args[0]);
        return;
    }
    switch (parsed_args[1][1]) {
        case 'r':
            printf("Reading file: %s\n", parsed_args[0]);
            mode = "r";
            break;
        case 'w':
            printf("Writing to file: %s\n", parsed_args[0]);
            mode = "w";
            break;
        case 'a':
            printf("Writing at the end (a) to file: %s\n", parsed_args[0]);
            mode = "a";
            break;
    }
    if (mode == NULL) {
        printf("Invalid mode: %s\n", parsed_args[1][1]);
        free(parsed_args);
        return;
    }
    FILE *file = fopen(parsed_args[0], mode);

    if (mode == "r") {
        char line[256];
        while (fgets(line,sizeof(line), file)) {
            printf("%s", line);
        }
    }

    printf("testing: %s\n", parsed_args[1][1]);
    fclose(file);
    file = NULL;
    free(parsed_args);
    return;
}

void exitcmd(char *args) {
    printf("Exit \n");
    exit(0);
}