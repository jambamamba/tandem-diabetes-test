#include "pump.h"

/* ---------------------------------------------------------------
 * INTERVIEW NOTE: Read for context, but you will not need to
 * modify this file. Interview tasks focus on app_init() in app.c.
 * --------------------------------------------------------------- */

/*
 * Pump state machine:
 * - Speed is clamped to [0, 100]
 * - Manual mode (from a SET_SPEED command) overrides the algorithm target
 * - Each tick moves current speed by at most 1 toward the desired target
 *   (this is the "ramp" behavior)
 */
static struct {
  int target;
  int current;
  int manual;
  int manual_target;
} pump_state;

static int clamp_speed(int value) {
  if (value < 0) {
    return 0;
  }
  if (value > 100) {
    return 100;
  }
  return value;
}

void pump_init(void) {
  pump_state.target = 0;
  pump_state.current = 0;
  pump_state.manual = 0;
  pump_state.manual_target = 0;
}

void pump_set_target(int target) {
  pump_state.target = clamp_speed(target);
}

void pump_set_manual(int enable, int target) {
  pump_state.manual = enable ? 1 : 0;
  if (pump_state.manual) {
    pump_state.manual_target = clamp_speed(target);
  }
}

void pump_step(void) {
  int desired = pump_state.manual ? pump_state.manual_target : pump_state.target;

  if (pump_state.current < desired) {
    pump_state.current += 1;
  } else if (pump_state.current > desired) {
    pump_state.current -= 1;
  }
}

int pump_get_speed(void) {
  return pump_state.current;
}

int pump_get_target(void) {
  return pump_state.manual ? pump_state.manual_target : pump_state.target;
}

int pump_is_manual(void) {
  return pump_state.manual;
}
