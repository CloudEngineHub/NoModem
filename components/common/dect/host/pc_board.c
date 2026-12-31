/* SPDX-License-Identifier: AGPL-3.0-or-later */
/* The board's end of the USB port (tower_host.c) on a pty, for pc_test.py. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "sdr_os.h"
#include "tower_host.h"

static int port;
int sdr_console_getc(void) { uint8_t c; return read(port, &c, 1) == 1 ? c : -1; }
int sdr_console_write(const char *text, size_t n) { while (n) { const ssize_t k = write(port, text, n); if (k > 0) text += k, n -= (size_t)k; else usleep(100); } return 0; }
int sdr_console_printf(const char *format, ...)
{
	char text[128];
	va_list a;
	va_start(a, format);
	const int n = vsnprintf(text, sizeof(text), format, a);
	va_end(a);
	return sdr_console_write(text, (size_t)n), n;
}
int64_t sdr_uptime_ms(void) { struct timespec t; return clock_gettime(CLOCK_MONOTONIC, &t), t.tv_sec * 1000LL + t.tv_nsec / 1000000; }
void sdr_sleep_us(uint32_t us) { usleep(us); }
static char typed[256];
static void key(uint8_t c) { const size_t n = strlen(typed); if (n < sizeof(typed) - 1) typed[n] = (char)c; }
const char *board_open(int fd) { return port = fd, tower_host_console = key, typed; }
