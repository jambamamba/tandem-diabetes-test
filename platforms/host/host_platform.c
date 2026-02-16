/* ---------------------------------------------------------------
 * INTERVIEW NOTE: Do not modify this file.
 * This is the host platform wiring — not part of any interview task.
 * --------------------------------------------------------------- */

#include "platform.h"

#include "comms.h"
#include "host_platform.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#if defined(_WIN32)
#include <windows.h>
#else
#include <time.h>
#endif

/*
 * Host implementation of the platform layer:
 * - time/sleep from OS clocks
 * - UART emulation from queued script commands
 * - binary log persistence to host_logs.bin
 * - tagged console logging
 */
#define RX_BUFFER_SIZE 512

static uint8_t rx_buffer[RX_BUFFER_SIZE];
static size_t rx_len = 0;
static size_t rx_pos = 0;
#if defined(_WIN32)
static LARGE_INTEGER qpc_freq;
static LARGE_INTEGER start_counter;
#else
static struct timespec start_time;
#endif
static FILE *store_fp = NULL;

static void queue_byte(uint8_t byte) {
  if (rx_len < RX_BUFFER_SIZE) {
    rx_buffer[rx_len++] = byte;
  }
}

static void queue_command(command_type_t cmd, uint8_t value) {
  queue_byte((uint8_t)cmd);
  if (cmd == CMD_SET_SPEED) {
    queue_byte(value);
  }
}

static void load_default_script(void) {
  queue_command(CMD_SET_SPEED, 30);
  queue_command(CMD_SET_SPEED, 70);
  queue_command(CMD_STOP, 0);
}

static void load_script_file(const char *path) {
  FILE *fp = fopen(path, "r");
  if (!fp) {
    platform_log("HOST", "Failed to open script '%s', using defaults\n", path);
    load_default_script();
    return;
  }

  char line[128];
  while (fgets(line, sizeof(line), fp)) {
    if (line[0] == '#' || line[0] == '\n') {
      continue;
    }

    int value = 0;
    if (sscanf(line, "SET_SPEED %d", &value) == 1) {
      if (value < 0) {
        value = 0;
      }
      if (value > 100) {
        value = 100;
      }
      queue_command(CMD_SET_SPEED, (uint8_t)value);
      continue;
    }

    if (strncmp(line, "STOP", 4) == 0) {
      queue_command(CMD_STOP, 0);
      continue;
    }
  }

  fclose(fp);
}

void host_platform_init(const char *script_path) {
#if defined(_WIN32)
  QueryPerformanceFrequency(&qpc_freq);
  QueryPerformanceCounter(&start_counter);
#else
  clock_gettime(CLOCK_MONOTONIC, &start_time);
#endif
  rx_len = 0;
  rx_pos = 0;

  if (script_path && script_path[0] != '\0') {
    load_script_file(script_path);
  } else {
    /* Keep host behavior deterministic when no script is provided. */
    load_default_script();
  }
}

uint32_t platform_time_ms(void) {
#if defined(_WIN32)
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  uint64_t ticks = (uint64_t)(now.QuadPart - start_counter.QuadPart);
  uint64_t ms = (ticks * 1000ULL) / (uint64_t)qpc_freq.QuadPart;
  return (uint32_t)ms;
#else
  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);

  uint64_t seconds = (uint64_t)(now.tv_sec - start_time.tv_sec);
  int64_t nsec = (int64_t)(now.tv_nsec - start_time.tv_nsec);
  if (nsec < 0) {
    seconds -= 1;
    nsec += 1000000000LL;
  }

  return (uint32_t)(seconds * 1000ULL + (uint64_t)nsec / 1000000ULL);
#endif
}

void platform_sleep_ms(uint32_t duration_ms) {
#if defined(_WIN32)
  Sleep((DWORD)duration_ms);
#else
  struct timespec req;
  req.tv_sec = duration_ms / 1000U;
  req.tv_nsec = (long)(duration_ms % 1000U) * 1000000L;
  nanosleep(&req, NULL);
#endif
}

int platform_uart_recv(uint8_t *out_byte) {
  if (rx_pos >= rx_len) {
    return 0;
  }

  *out_byte = rx_buffer[rx_pos++];
  return 1;
}

void platform_uart_send(const uint8_t *data, size_t len) {
  platform_log("UART", "TX %zu bytes\n", len);
  (void)data;
}

void platform_store_write(const void *data, size_t len) {
  if (!store_fp) {
    store_fp = fopen("host_logs.bin", "ab");
    if (!store_fp) {
      platform_log("HOST", "Failed to open host_logs.bin\n");
      return;
    }
  }

  fwrite(data, 1, len, store_fp);
  fflush(store_fp);
}

void platform_log(const char *tag, const char *fmt, ...) {
  va_list args;
  fprintf(stdout, "[%s] ", tag);
  va_start(args, fmt);
  vfprintf(stdout, fmt, args);
  va_end(args);
}
