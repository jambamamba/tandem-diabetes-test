#pragma once

#include <stddef.h>
#include <stdint.h>

/*
 * Buffered telemetry store.
 * Entries are batched in memory and flushed through `platform_store_write`.
 */
typedef struct {
  uint32_t time_ms;
  int target_speed;
  int current_speed;
  int manual_override;
} log_entry_t;

void logstore_init(void);
void logstore_write(const log_entry_t *entry);
void logstore_flush(void);
size_t logstore_pending(void);
