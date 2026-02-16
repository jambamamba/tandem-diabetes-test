#include "logstore.h"

#include "platform.h"

/* ---------------------------------------------------------------
 * INTERVIEW NOTE: Read for context, but you will not need to
 * modify this file. Interview tasks focus on app_init() in app.c.
 * --------------------------------------------------------------- */

/*
 * Fixed-size circular buffer for telemetry entries.
 * Entries accumulate in memory and are flushed in batches
 * through platform_store_write() to reduce I/O frequency.
 * Capacity: 64 entries before auto-flush.
 */
#define LOGSTORE_CAPACITY 64

static log_entry_t log_buffer[LOGSTORE_CAPACITY];
static size_t log_head = 0;
static size_t log_count = 0;

void logstore_init(void) {
  log_head = 0;
  log_count = 0;
}

void logstore_write(const log_entry_t *entry) {
  if (log_count >= LOGSTORE_CAPACITY) {
    logstore_flush();
  }

  size_t index = (log_head + log_count) % LOGSTORE_CAPACITY;
  log_buffer[index] = *entry;
  log_count++;
}

void logstore_flush(void) {
  if (log_count == 0) {
    return;
  }

  for (size_t i = 0; i < log_count; ++i) {
    size_t index = (log_head + i) % LOGSTORE_CAPACITY;
    platform_store_write(&log_buffer[index], sizeof(log_entry_t));
  }

  log_head = 0;
  log_count = 0;
}

size_t logstore_pending(void) {
  return log_count;
}
