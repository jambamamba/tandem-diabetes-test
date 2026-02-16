#pragma once

#include <stddef.h>
#include <stdint.h>

/*
 * Platform abstraction layer used by shared app modules.
 * Host and embedded targets provide different implementations.
 */
uint32_t platform_time_ms(void);
void platform_sleep_ms(uint32_t duration_ms);

int platform_uart_recv(uint8_t *out_byte);
void platform_uart_send(const uint8_t *data, size_t len);

void platform_store_write(const void *data, size_t len);
void platform_log(const char *tag, const char *fmt, ...);
