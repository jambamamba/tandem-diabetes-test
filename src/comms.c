#include "comms.h"

#include "platform.h"

/* ---------------------------------------------------------------
 * INTERVIEW NOTE: Read for context, but you will not need to
 * modify this file. Interview tasks focus on app_init() in app.c.
 * --------------------------------------------------------------- */

/*
 * Byte parser for a minimal command protocol.
 * Reads one byte at a time from platform_uart_recv().
 * SET_SPEED is a two-byte sequence (opcode + value);
 * STOP is a single byte. The parser is stateful to handle
 * the multi-byte case.
 */
static uint8_t pending_cmd = 0;

void comms_init(void) {
  pending_cmd = 0;  /* Reset parser state */
}

int comms_poll(command_t *out_cmd) {
  uint8_t byte = 0;
  while (platform_uart_recv(&byte)) {
    if (pending_cmd == 0) {
      if (byte == CMD_SET_SPEED) {
        pending_cmd = byte;
        continue;
      }
      if (byte == CMD_STOP) {
        out_cmd->type = CMD_STOP;
        out_cmd->value = 0;
        pending_cmd = 0;
        return 1;
      }
      continue;
    }

    if (pending_cmd == CMD_SET_SPEED) {
      out_cmd->type = CMD_SET_SPEED;
      out_cmd->value = (int)byte;
      pending_cmd = 0;
      return 1;
    }

    pending_cmd = 0;
  }

  return 0;
}
