#include "stdio-text-protocol/stdio-text-protocol.h"
#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#define LINE_SIZE 64
static char line[LINE_SIZE];
static unsigned length;
static bool truncated;
static command_t command;
void stdio_text_protocol_init(void) { length = 0; truncated = false; }
const command_t *stdio_text_protocol_handle(void)
{
    int c = getchar_timeout_us(0);
    if (c == PICO_ERROR_TIMEOUT) return NULL;
    if (c == '\r' || c == '\n') {
        if (!length && !truncated) return NULL;
        putchar('\n');
        line[length] = '\0';
        command = (command_t){ .truncated = truncated };
        length = 0;
        truncated = false;
        char *word = strtok(line, " ");
        if (!word) return NULL;
        command.name = word;
        while ((word = strtok(NULL, " ")) != NULL) {
            if (command.argc < COMMAND_MAX_ARGS) command.argv[command.argc++] = word;
            else command.truncated = true;
        }
        return &command;
    }
    if (c == '\b' || c == 127) {
        if (length) { --length; truncated = false; printf("\b \b"); }
    } else if (c >= 32 && c <= 126) {
        if (length < LINE_SIZE - 1) { line[length++] = (char)c; putchar(c); }
        else truncated = true;
    }
    return NULL;
}
