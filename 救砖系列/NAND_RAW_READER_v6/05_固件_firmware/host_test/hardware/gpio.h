#pragma once
#include <stdint.h>
#include <stdbool.h>
enum { GPIO_IN = 0, GPIO_OUT = 1 };
void gpio_init(unsigned gpio);
void gpio_set_dir(unsigned gpio, int dir);
void gpio_put(unsigned gpio, bool value);
bool gpio_get(unsigned gpio);
void gpio_pull_up(unsigned gpio);
void gpio_disable_pulls(unsigned gpio);
typedef enum { GPIO_FUNC_SIO = 5 } gpio_function_t;
void gpio_set_function(unsigned gpio, gpio_function_t fn);
