#pragma once
#include <stdint.h>
#include <stdbool.h>
bool status_led_init(void);
bool colored_status_led_set_on_with_color(uint32_t color);
