/* ---------------------------------------------------------------
 * INTERVIEW NOTE: Do not modify this file.
 * This is the embedded platform wiring — not part of any interview task.
 * --------------------------------------------------------------- */

#include "platform.h"

#include <stdarg.h>
#include <stdio.h>

/*
 * Stubbed embedded platform layer for interview portability.
 * No real UART/storage/logging side effects are performed here.
 */
static uint32_t fake_time_ms = 0;

uint32_t platform_time_ms(void) {
  return fake_time_ms;
}

void platform_sleep_ms(uint32_t duration_ms) {
  fake_time_ms += duration_ms;
}

int platform_uart_recv(uint8_t *out_byte) {
  (void)out_byte;
  return 0;
}

void platform_uart_send(const uint8_t *data, size_t len) {
  (void)data;
  (void)len;
}

void platform_store_write(const void *data, size_t len) {
  (void)data;
  (void)len;
}

void platform_log(const char *tag, const char *fmt, ...) {
  (void)tag;
  (void)fmt;
}
