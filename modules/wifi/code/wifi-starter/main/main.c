#include "esp_log.h"
#include "sdkconfig.h"
#include "status_led.h"

static const char *TAG = "wifi";

// TODO 1: start Wi-Fi in station mode and scan for networks.
// Print the SSID, RSSI and channel of each network, then print the strongest network.
static void scan_networks(void)
{
}

// TODO 2: connect to CONFIG_WORKSHOP_WIFI_SSID, and return when the board has an IP address.
// Show the state on the LED: yellow when connected, green with an IP address, red when disconnected.
static void connect_wifi(void)
{
}

// TODO 3: send GET <CONFIG_WORKSHOP_SERVER_URL>/hello?name=<CONFIG_WORKSHOP_NAME>.
// Print the status code and the response body.
static void say_hello(void)
{
}

void app_main(void)
{
    ESP_LOGI(TAG, "Wi-Fi exercise");
    status_led_init();
    status_led_set(0, 0, 255);

    scan_networks();
    connect_wifi();
    say_hello();
}
