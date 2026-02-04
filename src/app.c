#include "app.h"

#include "algo.h"
#include "comms.h"
#include "logstore.h"
#include "platform.h"
#include "pump.h"

void app_init(void) {
  comms_init();
  pump_init();
  algo_init();
  logstore_init();
}

void app_step(void) {
  command_t cmd;
  while (comms_poll(&cmd)) {
    if (cmd.type == CMD_SET_SPEED) {
      pump_set_manual(1, cmd.value);
      platform_log("COMMS", "Manual speed command: %d\n", cmd.value);
    } else if (cmd.type == CMD_STOP) {
      pump_set_manual(0, 0);
      pump_set_target(0);
      platform_log("COMMS", "Stop command\n");
    }
  }

  if (!pump_is_manual()) {
    int algo_target = algo_step();
    pump_set_target(algo_target);
  }

  pump_step();

  log_entry_t entry = {
    .time_ms = platform_time_ms(),
    .target_speed = pump_get_target(),
    .current_speed = pump_get_speed(),
    .manual_override = pump_is_manual()
  };
  logstore_write(&entry);

  if (logstore_pending() >= 16) {
    logstore_flush();
  }

  platform_log(
    "APP",
    "t=%u target=%d speed=%d mode=%s\n",
    entry.time_ms,
    entry.target_speed,
    entry.current_speed,
    entry.manual_override ? "manual" : "auto"
  );
}
