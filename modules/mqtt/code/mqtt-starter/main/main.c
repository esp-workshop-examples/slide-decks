#include "esp_log.h"
#include "sdkconfig.h"
#include "status_led.h"
#include "wifi_connect.h"

#define CHAT_TOPIC    "workshop/" CONFIG_WORKSHOP_NAME "/chat"
#define LED_TOPIC     "workshop/" CONFIG_WORKSHOP_NAME "/led"
#define ALL_LED_TOPIC "workshop/all/led"
#define BUZZ_TOPIC    "workshop/" CONFIG_WORKSHOP_NAME "/buzz"

static const char *TAG = "mqtt";

// TODO 1: connect to CONFIG_WORKSHOP_BROKER_URI. When the client connects, publish "Hello world!" to CHAT_TOPIC.
// TODO 2: subscribe to LED_TOPIC and ALL_LED_TOPIC. Set the LED to each color that arrives, for example "#FF8800".
static void start_mqtt(void)
{
}

// TODO 3: when you push the button on CONFIG_WORKSHOP_BUTTON_GPIO, publish "buzz" to BUZZ_TOPIC.
static void start_buzzer(void)
{
}

void app_main(void)
{
    ESP_LOGI(TAG, "MQTT exercise as %s", CONFIG_WORKSHOP_NAME);
    status_led_init();
    wifi_connect();

    start_mqtt();
    start_buzzer();
}
