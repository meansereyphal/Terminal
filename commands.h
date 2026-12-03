#ifndef COMMANDS_H
#define COMMANDS_H

typedef struct {
    char *name;
    char *des;
    void (*funct)(char *args);
} command;

extern command commands_list[];
extern int total_commands;

void help(char *args);
void exitcmd(char *args);
void openfile(char *args);

#endif