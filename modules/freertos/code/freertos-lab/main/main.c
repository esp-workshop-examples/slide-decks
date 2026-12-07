#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "sdkconfig.h"
#include "lab.h"

#define BUTTON_GPIO CONFIG_LAB_BUTTON_GPIO

// TODO 1: two tasks, one on each core, add to this counter. Make the total correct.
static volatile int32_t s_counter;

static void add_one(void)
{
    int32_t value = s_counter;
    s_counter = value + 1;
}

static void counter_task(void *arg)
{
    for (int i = 0; i < LAB_COUNT_PER_TASK; i++) {
        add_one();
    }
    lab_counter_report(s_counter);
    vTaskDelete(NULL);
}

// TODO 3: the sensor task reads a sample every 10 ms. The process task must get each sample, in order.
static lab_sample_t s_latest;
static volatile bool s_has_new;

static void sensor_task(void *arg)
{
    TickType_t last_wake = xTaskGetTickCount();
    while (1) {
        lab_sensor_read(&s_latest);
        s_has_new = true;
        xTaskDelayUntil(&last_wake, pdMS_TO_TICKS(10));
    }
}

static void process_task(void *arg)
{
    while (1) {
        if (s_has_new) {
            s_has_new = false;
            lab_sensor_process(&s_latest);
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

// TODO 4: also call lab_upload_press() for each press. The LED must still change at once.
static void on_button_press(void)
{
    lab_led_next();
    lab_count_press();
}

// TODO 2: wake this task on each press of the button. Do not poll.
static void button_task(void *arg)
{
    while (1) {
        if (gpio_get_level(BUTTON_GPIO) == 0) {
            on_button_press();
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void app_main(void)
{
    lab_init();

    gpio_config_t button = {
        .pin_bit_mask = 1ULL << BUTTON_GPIO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
    };
    gpio_config(&button);

    xTaskCreatePinnedToCore(counter_task, "count1", 2048, NULL, 5, NULL, 1);
    xTaskCreatePinnedToCore(counter_task, "count0", 2048, NULL, 5, NULL, 0);
    xTaskCreate(sensor_task, "sensor", 3072, NULL, 6, NULL);
    xTaskCreate(process_task, "process", 3072, NULL, 4, NULL);
    xTaskCreate(button_task, "button", 3072, NULL, 5, NULL);
}
