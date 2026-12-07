#pragma once
#include <stdint.h>

/** @brief Start the RGB LED driver on CONFIG_STATUS_LED_GPIO. */
void status_led_init(void);

/** @brief Set the LED color. Each value is 0 to 255. */
void status_led_set(uint8_t red, uint8_t green, uint8_t blue);
