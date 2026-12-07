#include <stdatomic.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "status_led.h"
#include "lab.h"

#define SAMPLES_PER_REPORT  500
#define SAMPLES_PER_WRITE   50
#define WRITE_TIME_MS       300
#define UPLOAD_TIME_MS      1500

static const char *TAG = "lab";

static int64_t s_start_us;
static atomic_int s_reports;

static uint32_t s_next_seq;
static uint32_t s_expected_seq;
static uint32_t s_received;
static uint32_t s_lost;
static uint32_t s_wrong;
static uint32_t s_next_report = SAMPLES_PER_REPORT;

static atomic_int s_color;
static atomic_int s_presses;
static atomic_int s_uploads;

void lab_init(void)
{
    status_led_init();
    status_led_set(0, 0, 0);
    ESP_LOGI(TAG, "FreeRTOS lab: TODO 1 counter, TODO 2 button, TODO 3 sensor, TODO 4 listeners");
    s_start_us = esp_timer_get_time();
}

void lab_counter_report(int32_t counter)
{
    if (atomic_fetch_add(&s_reports, 1) + 1 < 2) {
        return;
    }
    int32_t expected = 2 * LAB_COUNT_PER_TASK;
    int64_t ms = (esp_timer_get_time() - s_start_us) / 1000;
    if (counter == expected) {
        ESP_LOGI(TAG, "TODO 1 counter: %ld of %ld in %lld ms: PASS", (long)counter, (long)expected, ms);
    } else {
        ESP_LOGE(TAG, "TODO 1 counter: %ld of %ld in %lld ms: FAIL", (long)counter, (long)expected, ms);
    }
}

void lab_sensor_read(lab_sample_t *sample)
{
    sample->seq = s_next_seq++;
    sample->value = (int32_t)(esp_timer_get_time() / 1000 % 1000);
}

void lab_sensor_process(const lab_sample_t *sample)
{
    if (sample->seq > s_expected_seq) {
        s_lost += sample->seq - s_expected_seq;
    } else if (sample->seq < s_expected_seq) {
        s_wrong++;
    }
    s_expected_seq = sample->seq + 1;
    s_received++;

    if (s_received % SAMPLES_PER_WRITE == 0) {
        vTaskDelay(pdMS_TO_TICKS(WRITE_TIME_MS));
    }
    if (s_expected_seq >= s_next_report) {
        s_next_report = s_expected_seq + SAMPLES_PER_REPORT;
        bool pass = s_lost == 0 && s_wrong == 0;
        esp_log_level_t level = pass ? ESP_LOG_INFO : ESP_LOG_ERROR;
        ESP_LOG_LEVEL(level, TAG, "TODO 3 sensor: %lu received, %lu lost, %lu out of order: %s",
                      (unsigned long)s_received, (unsigned long)s_lost, (unsigned long)s_wrong,
                      pass ? "PASS" : "FAIL");
    }
}

void lab_led_next(void)
{
    static const uint8_t colors[][3] = {{40, 0, 0}, {0, 40, 0}, {0, 0, 40}, {40, 40, 40}};
    int i = atomic_fetch_add(&s_color, 1) % 4;
    status_led_set(colors[i][0], colors[i][1], colors[i][2]);
}

void lab_count_press(void)
{
    ESP_LOGI(TAG, "press %d", atomic_fetch_add(&s_presses, 1) + 1);
}

void lab_upload_press(void)
{
    int n = atomic_fetch_add(&s_uploads, 1) + 1;
    ESP_LOGI(TAG, "upload %d: start", n);
    vTaskDelay(pdMS_TO_TICKS(UPLOAD_TIME_MS));
    ESP_LOGI(TAG, "upload %d: done", n);
}
