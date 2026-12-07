#include "status_led.h"
#include "esp_err.h"
#include "led_strip.h"
#include "sdkconfig.h"

// The LED is very bright at full power, so scale 255 down to 32.
#define LED_SCALE(v) ((uint32_t)(v) * 32 / 255)

static led_strip_handle_t s_strip;

void status_led_init(void)
{
    led_strip_config_t strip_config = {
        .strip_gpio_num = CONFIG_STATUS_LED_GPIO,
        .max_leds = 1,
    };
    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = 10 * 1000 * 1000,
    };
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &s_strip));
    led_strip_clear(s_strip);
}

void status_led_set(uint8_t red, uint8_t green, uint8_t blue)
{
    led_strip_set_pixel(s_strip, 0, LED_SCALE(red), LED_SCALE(green), LED_SCALE(blue));
    led_strip_refresh(s_strip);
}
