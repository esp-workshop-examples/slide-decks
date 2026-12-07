// Solution for mqtt-starter/main/main.c.
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "mqtt_client.h"
#include "sdkconfig.h"
#include "status_led.h"
#include "wifi_connect.h"

#define CHAT_TOPIC    "workshop/" CONFIG_WORKSHOP_NAME "/chat"
#define LED_TOPIC     "workshop/" CONFIG_WORKSHOP_NAME "/led"
#define ALL_LED_TOPIC "workshop/all/led"
#define BUZZ_TOPIC    "workshop/" CONFIG_WORKSHOP_NAME "/buzz"

static const char *TAG = "mqtt";
static esp_mqtt_client_handle_t s_client;

// Set the LED from "#RRGGBB". The MQTT data has no '\0' at the end.
static void set_led_from(const char *data, int len)
{
    char text[8];
    unsigned int rgb;
    if (len != 7 || data[0] != '#') {
        return;
    }
    memcpy(text, data, 7);
    text[7] = '\0';
    if (sscanf(text, "#%6x", &rgb) == 1) {
        status_led_set(rgb >> 16, (rgb >> 8) & 0xFF, rgb & 0xFF);
    }
}

static void on_mqtt_event(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    esp_mqtt_event_handle_t event = data;

    switch ((esp_mqtt_event_id_t)id) {
    case MQTT_EVENT_CONNECTED:
        ESP_LOGI(TAG, "Connected to the broker");
        esp_mqtt_client_publish(s_client, CHAT_TOPIC, "Hello world!", 0, 1, 0);
        esp_mqtt_client_subscribe(s_client, LED_TOPIC, 0);
        esp_mqtt_client_subscribe(s_client, ALL_LED_TOPIC, 0);
        break;
    case MQTT_EVENT_DISCONNECTED:
        ESP_LOGW(TAG, "Disconnected from the broker");
        break;
    case MQTT_EVENT_DATA:
        ESP_LOGI(TAG, "%.*s: %.*s", event->topic_len, event->topic, event->data_len, event->data);
        set_led_from(event->data, event->data_len);
        break;
    default:
        break;
    }
}

// TODO 1: connect to CONFIG_WORKSHOP_BROKER_URI. When the client connects, publish "Hello world!" to CHAT_TOPIC.
// TODO 2: subscribe to LED_TOPIC and ALL_LED_TOPIC. Set the LED to each color that arrives, for example "#FF8800".
static void start_mqtt(void)
{
    esp_mqtt_client_config_t config = {
        .broker.address.uri = CONFIG_WORKSHOP_BROKER_URI,
    };
    s_client = esp_mqtt_client_init(&config);
    ESP_ERROR_CHECK(esp_mqtt_client_register_event(s_client, ESP_EVENT_ANY_ID, on_mqtt_event, NULL));
    ESP_ERROR_CHECK(esp_mqtt_client_start(s_client));
}

static void button_task(void *arg)
{
    int last = 1;
    while (1) {
        int level = gpio_get_level(CONFIG_WORKSHOP_BUTTON_GPIO);
        if (last == 1 && level == 0) {
            ESP_LOGI(TAG, "Buzz");
            esp_mqtt_client_publish(s_client, BUZZ_TOPIC, "buzz", 0, 0, 0);
        }
        last = level;
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

// TODO 3: when you push the button on CONFIG_WORKSHOP_BUTTON_GPIO, publish "buzz" to BUZZ_TOPIC.
static void start_buzzer(void)
{
    gpio_config_t io = {
        .pin_bit_mask = 1ULL << CONFIG_WORKSHOP_BUTTON_GPIO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&io));
    xTaskCreate(button_task, "button", 4096, NULL, 5, NULL);
}

void app_main(void)
{
    ESP_LOGI(TAG, "MQTT exercise as %s", CONFIG_WORKSHOP_NAME);
    status_led_init();
    wifi_connect();

    start_mqtt();
    start_buzzer();
}
