#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "esp_event.h"
#include "esp_log.h"
#include "sdkconfig.h"
#include "lab.h"

#define BUTTON_GPIO CONFIG_LAB_BUTTON_GPIO
#define SAMPLE_QUEUE_LEN 64
#define DEBOUNCE_MS 50

static const char *TAG = "solution";

// TODO 1: a spinlock makes the read and the write one step. A mutex, an atomic or a local sum also work.
static volatile int32_t s_counter;
static portMUX_TYPE s_counter_lock = portMUX_INITIALIZER_UNLOCKED;

static void add_one(void)
{
    taskENTER_CRITICAL(&s_counter_lock);
    int32_t value = s_counter;
    s_counter = value + 1;
    taskEXIT_CRITICAL(&s_counter_lock);
}

static void counter_task(void *arg)
{
    for (int i = 0; i < LAB_COUNT_PER_TASK; i++) {
        add_one();
    }
    lab_counter_report(s_counter);
    vTaskDelete(NULL);
}

// TODO 3: a queue keeps each sample, in order, while the process task is busy.
static QueueHandle_t s_sample_queue;

static void sensor_task(void *arg)
{
    TickType_t last_wake = xTaskGetTickCount();
    while (1) {
        lab_sample_t sample;
        lab_sensor_read(&sample);
        if (xQueueSend(s_sample_queue, &sample, 0) != pdTRUE) {
            ESP_LOGW(TAG, "sample queue full");
        }
        xTaskDelayUntil(&last_wake, pdMS_TO_TICKS(10));
    }
}

static void process_task(void *arg)
{
    lab_sample_t sample;
    while (1) {
        xQueueReceive(s_sample_queue, &sample, portMAX_DELAY);
        lab_sensor_process(&sample);
    }
}

// TODO 4: each listener is an event handler. The slow upload runs in its own task.
ESP_EVENT_DEFINE_BASE(BUTTON_EVENT);
enum { BUTTON_EVENT_PRESS };

static TaskHandle_t s_upload_task;

static void upload_task(void *arg)
{
    while (1) {
        ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
        lab_upload_press();
    }
}

static void on_led(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    lab_led_next();
}

static void on_count(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    lab_count_press();
}

static void on_upload(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    xTaskNotifyGive(s_upload_task);
}

static void on_button_press(void)
{
    esp_event_post(BUTTON_EVENT, BUTTON_EVENT_PRESS, NULL, 0, pdMS_TO_TICKS(100));
}

// TODO 2: the ISR gives a task notification. The task blocks until it comes.
static TaskHandle_t s_button_task;

static void IRAM_ATTR button_isr(void *arg)
{
    BaseType_t woken = pdFALSE;
    vTaskNotifyGiveFromISR(s_button_task, &woken);
    portYIELD_FROM_ISR(woken);
}

static void button_task(void *arg)
{
    while (1) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(DEBOUNCE_MS));
        ulTaskNotifyTake(pdTRUE, 0);
        if (gpio_get_level(BUTTON_GPIO) == 0) {
            on_button_press();
        }
    }
}

void app_main(void)
{
    lab_init();

    gpio_config_t button = {
        .pin_bit_mask = 1ULL << BUTTON_GPIO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .intr_type = GPIO_INTR_NEGEDGE,
    };
    gpio_config(&button);

    s_sample_queue = xQueueCreate(SAMPLE_QUEUE_LEN, sizeof(lab_sample_t));

    ESP_ERROR_CHECK(esp_event_loop_create_default());
    xTaskCreate(upload_task, "upload", 3072, NULL, 3, &s_upload_task);
    ESP_ERROR_CHECK(esp_event_handler_register(BUTTON_EVENT, BUTTON_EVENT_PRESS, on_led, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(BUTTON_EVENT, BUTTON_EVENT_PRESS, on_count, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(BUTTON_EVENT, BUTTON_EVENT_PRESS, on_upload, NULL));

    xTaskCreatePinnedToCore(counter_task, "count1", 2048, NULL, 5, NULL, 1);
    xTaskCreatePinnedToCore(counter_task, "count0", 2048, NULL, 5, NULL, 0);
    xTaskCreate(sensor_task, "sensor", 3072, NULL, 6, NULL);
    xTaskCreate(process_task, "process", 3072, NULL, 4, NULL);
    xTaskCreate(button_task, "button", 3072, NULL, 5, &s_button_task);

    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(gpio_isr_handler_add(BUTTON_GPIO, button_isr, NULL));
}
