#pragma once

#include <stdint.h>

/*
 * Command parser interface.
 * Converts bytes from `platform_uart_recv` into structured commands.
 */
typedef enum {
  CMD_NONE = 0,
  CMD_SET_SPEED = 1,
  CMD_STOP = 2
} command_type_t;

typedef struct {
  command_type_t type;
  int value;
} command_t;

void comms_init(void);
int comms_poll(command_t *out_cmd);
