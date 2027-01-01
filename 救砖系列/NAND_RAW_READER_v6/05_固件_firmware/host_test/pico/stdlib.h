#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
typedef uint64_t absolute_time_t;
void busy_wait_at_least_cycles(uint32_t cycles);
void tight_loop_contents(void);
void sleep_ms(uint32_t ms);
void sleep_us(uint64_t us);
absolute_time_t make_timeout_time_us(uint64_t us);
bool time_reached(absolute_time_t t);
absolute_time_t get_absolute_time(void);
uint32_t to_ms_since_boot(absolute_time_t t);
void stdio_init_all(void);
bool stdio_usb_connected(void);
int getchar_timeout_us(uint32_t timeout_us);
size_t test_fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream);
int test_fflush(FILE *stream);
