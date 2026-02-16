#include "app.h"

#include "algo.h"
#include "comms.h"
#include "logstore.h"
#include "platform.h"
#include "pump.h"

/*
 * App module:
 * - owns control-loop ordering
 * - routes parsed commands to pump/manual mode
 * - coordinates algorithm target generation and telemetry logging
 *
 * Interview tasks focus on app_init() below.
 * app_step() is the runtime control loop. You can read it for context but
 * you will not need to change it.
 */

/* Initializes all subsystems. */
void app_init(void) {
  comms_init();
  pump_init();
  algo_init();
  logstore_init();
}


/* --------------------------------------------------------------------
 * Everything below runs the control loop. You cead for understanding,
 * but interview tasks will not require changes here.
 * -------------------------------------------------------------------- */
void app_step(void) {
  /* Drain pending UART commands first so manual updates are applied immediately. */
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

  /* Auto mode computes target each tick; manual mode keeps caller-provided target. */
  if (!pump_is_manual()) {
    int algo_target = algo_step();
    pump_set_target(algo_target);
  }

  /* Apply one ramp step toward desired speed. */
  pump_step();

  /* Capture telemetry for this tick. */
  log_entry_t entry = {
    .time_ms = platform_time_ms(),
    .target_speed = pump_get_target(),
    .current_speed = pump_get_speed(),
    .manual_override = pump_is_manual()
  };
  logstore_write(&entry);

  /* Flush in chunks to reduce platform storage write frequency. */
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
