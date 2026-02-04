#include "comms.h"

#include "platform.h"

static uint8_t pending_cmd = 0;

void comms_init(void) {
  pending_cmd = 0;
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
