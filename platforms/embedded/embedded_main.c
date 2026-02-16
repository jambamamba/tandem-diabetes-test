/* ---------------------------------------------------------------
 * INTERVIEW NOTE: Do not modify this file.
 * This is the embedded platform wiring — not part of any interview task.
 * --------------------------------------------------------------- */

#include "app.h"
#include "logstore.h"
#include "platform.h"

/*
 * Minimal embedded-style entrypoint.
 * Real firmware would run indefinitely; this sample runs a bounded loop.
 */
int main(void) {
  app_init();

  for (int i = 0; i < 100; ++i) {
    app_step();
    platform_sleep_ms(100);
  }

  logstore_flush();
  return 0;
}
