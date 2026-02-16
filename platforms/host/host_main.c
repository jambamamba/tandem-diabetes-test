/* ---------------------------------------------------------------
 * INTERVIEW NOTE: Do not modify this file.
 * This is the host platform wiring — not part of any interview task.
 * --------------------------------------------------------------- */

#include "app.h"
#include "host_platform.h"
#include "logstore.h"
#include "platform.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Host simulation entrypoint.
 * Runs the shared app loop for N steps and uses host platform adapters.
 */
static void print_usage(const char *prog) {
  printf("Usage: %s [--steps N] [--script path]\n", prog);
}

int main(int argc, char **argv) {
  int steps = 50;
  const char *script_path = NULL;

  for (int i = 1; i < argc; ++i) {
    if (strcmp(argv[i], "--steps") == 0 && i + 1 < argc) {
      steps = atoi(argv[++i]);
      continue;
    }
    if (strcmp(argv[i], "--script") == 0 && i + 1 < argc) {
      script_path = argv[++i];
      continue;
    }
    if (strcmp(argv[i], "--help") == 0) {
      print_usage(argv[0]);
      return 0;
    }

    print_usage(argv[0]);
    return 1;
  }

  host_platform_init(script_path);
  app_init();

  for (int i = 0; i < steps; ++i) {
    app_step();
    platform_sleep_ms(100);
  }

  logstore_flush();
  platform_log("HOST", "Run complete. Logs written to host_logs.bin\n");
  return 0;
}
