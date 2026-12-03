#include <stdio.h>
#include "commands.h"

command commands_list[] = {
    {"help", "Show list of commands", help},
    {"exit", "Exit the terminal", exitcmd},
    {"openfile", "Open a file", openfile}
};

int total_commands = sizeof(commands_list) / sizeof(commands_list[0]);