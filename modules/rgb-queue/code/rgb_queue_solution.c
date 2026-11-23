/* RGB with a queue: solution of the workshop challenge.
   Copy this file to main/blink_example_main.c in your Blink project. */
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "led_strip.h"
#include "sdkconfig.h"

#if !CONFIG_BLINK_LED_STRIP
#error "Set Blink LED type to LED strip in idf.py menuconfig"
#endif

#define LED_LEVEL 16 /* Brightness of one channel when on, 0 to 255 */

static const char *TAG = "rgb";

typedef enum {
    LED_RED,
    LED_GREEN,
    LED_BLUE,
} led_channel_t;

/* One command: set one channel on or off. */
typedef struct {
    led_channel_t channel;
    bool on;
} led_cmd_t;

static QueueHandle_t s_led_queue;
static led_strip_handle_t s_strip;

static void configure_led(void)
{
    led_strip_config_t strip_config = {
        .strip_gpio_num = CONFIG_BLINK_GPIO,
        .max_leds = 1,
    };
    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = 10 * 1000 * 1000,
    };
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &s_strip));
    led_strip_clear(s_strip);
}

/* The only task that writes to the LED. It waits for commands on s_led_queue. */
static void led_task(void *arg)
{
    uint8_t level[3] = {0, 0, 0};
    led_cmd_t cmd;

    while (1) {
        xQueueReceive(s_led_queue, &cmd, portMAX_DELAY);
        level[cmd.channel] = cmd.on ? LED_LEVEL : 0;
        led_strip_set_pixel(s_strip, 0, level[LED_RED], level[LED_GREEN], level[LED_BLUE]);
        led_strip_refresh(s_strip);
        ESP_LOGI(TAG, "R %3d  G %3d  B %3d", level[LED_RED], level[LED_GREEN], level[LED_BLUE]);
    }
}

typedef struct {
    led_channel_t channel;
    int period_ms;
} blink_cfg_t;

/* Static, because the tasks read it after app_main() returns. */
static const blink_cfg_t s_blink_cfgs[] = {
    {LED_RED, 500},
    {LED_GREEN, 700},
    {LED_BLUE, 1100},
};

static void blink_task(void *arg)
{
    const blink_cfg_t *cfg = arg;
    led_cmd_t cmd = {.channel = cfg->channel, .on = false};

    while (1) {
        cmd.on = !cmd.on;
        xQueueSend(s_led_queue, &cmd, portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(cfg->period_ms));
    }
}

void app_main(void)
{
    configure_led();
    s_led_queue = xQueueCreate(8, sizeof(led_cmd_t));
    xTaskCreate(led_task, "led", 4096, NULL, 6, NULL);

    for (int i = 0; i < 3; i++) {
        xTaskCreate(blink_task, "blink", 4096, (void *)&s_blink_cfgs[i], 5, NULL);
    }
}
