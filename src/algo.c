#include "algo.h"

#include "platform.h"

/* ---------------------------------------------------------------
 * INTERVIEW NOTE: Read for context
 * --------------------------------------------------------------- */

/*
 * Simple triangular-wave target profile.
 * Generates a speed target that ramps 0 → 100 over 10 seconds,
 * then 100 → 0 over 10 seconds, repeating.
 * Used in auto mode when no manual command is active.
 */
static uint32_t start_ms = 0;

void algo_init(void) {
  start_ms = platform_time_ms();  /* Capture baseline for elapsed-time calc */
}

int algo_step(void) {
  uint32_t elapsed_ms = platform_time_ms() - start_ms;
  uint32_t seconds = elapsed_ms / 1000U;
  int phase = (int)(seconds % 20U);
  int target = 0;

  if (phase < 10) {
    target = phase * 10;
  } else {
    target = (20 - phase) * 10;
  }

  return target;
}
