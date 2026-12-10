#include "api/api.h"
#include "api/api-commands.h"
#include <stdio.h>
#include <string.h>
void api_handle(const command_t *command)
{
    if (!command) return;
    if (command->truncated) {
        printf("error: command longer than 63 characters or 4 arguments\n"); return;
    }
    if (strcmp(command->name, "help") == 0) {
        printf("%-16s list of commands\n", "help");
        for (size_t i = 0; i < command_count; ++i) printf("%-16s %s\n", commands[i].name, commands[i].help);
        return;
    }
    for (size_t i = 0; i < command_count; ++i) {
        if (strcmp(command->name, commands[i].name) == 0) {
            if (commands[i].callback != NULL) commands[i].callback(command);
            return;
        }
    }
    printf("error: unknown command '%s', try help\n", command->name);
}
