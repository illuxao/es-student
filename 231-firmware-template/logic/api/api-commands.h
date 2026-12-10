#pragma once
#include <stddef.h>
#include "stdio-text-protocol/stdio-text-protocol.h"
typedef void (*command_handler_t)(const command_t *command);
typedef struct { const char *name; const char *help; command_handler_t callback; } api_command_t;
extern const api_command_t commands[];
extern const size_t command_count;
