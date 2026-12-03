#include <stdio.h>
#include "commands.h"
#include <string.h>
#include <ctype.h>

int main() {
    char cmd[1024];
    bool found = false;
    while (true) {
        found = false;
        printf("> ");
        fgets(cmd, sizeof(cmd), stdin);
        char *function = strtok(cmd, " \n\0");
        for (int i = 0; i < total_commands; i++) {
            if (_stricmp(function, commands_list[i].name) == 0) {
                commands_list[i].funct(cmd);
                found = true;
                break;
            }
        }
        if (!found) {
            printf("Command not found: %s\n", function);
            printf("Use 'help' command to see the list of available commands.\n");
        }
    }
}