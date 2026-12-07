// Solution for wifi-starter/main/main.c.
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "esp_event.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs_flash.h"
#include "sdkconfig.h"
#include "status_led.h"

#define MAX_APS    20
#define GOT_IP_BIT BIT0

static const char *TAG = "wifi";
static EventGroupHandle_t s_wifi_events;
static wifi_ap_record_t s_aps[MAX_APS];

// TODO 1: start Wi-Fi in station mode and scan for networks.
// Print the SSID, RSSI and channel of each network, then print the strongest network.
static void scan_networks(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t init = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&init));
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_ERROR_CHECK(esp_wifi_scan_start(NULL, true));
    uint16_t found = 0;
    ESP_ERROR_CHECK(esp_wifi_scan_get_ap_num(&found));
    uint16_t count = MAX_APS;
    ESP_ERROR_CHECK(esp_wifi_scan_get_ap_records(&count, s_aps));
    ESP_LOGI(TAG, "Found %d networks. Show %d.", found, count);

    int strongest = -1;
    for (int i = 0; i < count; i++) {
        ESP_LOGI(TAG, "%2d  %-32s  %4d dBm  channel %2d",
                 i + 1, (char *)s_aps[i].ssid, s_aps[i].rssi, s_aps[i].primary);
        if (strongest < 0 || s_aps[i].rssi > s_aps[strongest].rssi) {
            strongest = i;
        }
    }
    if (strongest >= 0) {
        ESP_LOGI(TAG, "Strongest: %s (%d dBm)", (char *)s_aps[strongest].ssid, s_aps[strongest].rssi);
    }
}

static void on_wifi_event(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    if (base == WIFI_EVENT && id == WIFI_EVENT_STA_CONNECTED) {
        ESP_LOGI(TAG, "Connected to the access point");
        status_led_set(255, 160, 0);
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        wifi_event_sta_disconnected_t *event = data;
        ESP_LOGW(TAG, "Disconnected (reason %d). Connect again.", event->reason);
        status_led_set(255, 0, 0);
        esp_wifi_connect();
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *event = data;
        ESP_LOGI(TAG, "Got IP address " IPSTR, IP2STR(&event->ip_info.ip));
        status_led_set(0, 255, 0);
        xEventGroupSetBits(s_wifi_events, GOT_IP_BIT);
    }
}

// TODO 2: connect to CONFIG_WORKSHOP_WIFI_SSID, and return when the board has an IP address.
// Show the state on the LED: yellow when connected, green with an IP address, red when disconnected.
static void connect_wifi(void)
{
    s_wifi_events = xEventGroupCreate();
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_wifi_event, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, on_wifi_event, NULL));

    wifi_config_t config = {
        .sta = {
            .ssid = CONFIG_WORKSHOP_WIFI_SSID,
            .password = CONFIG_WORKSHOP_WIFI_PASSWORD,
        },
    };
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &config));
    ESP_ERROR_CHECK(esp_wifi_connect());
    xEventGroupWaitBits(s_wifi_events, GOT_IP_BIT, pdFALSE, pdTRUE, portMAX_DELAY);
}

// TODO 3: send GET <CONFIG_WORKSHOP_SERVER_URL>/hello?name=<CONFIG_WORKSHOP_NAME>.
// Print the status code and the response body.
static void say_hello(void)
{
    char body[256] = {0};
    esp_http_client_config_t config = {
        .url = CONFIG_WORKSHOP_SERVER_URL "/hello?name=" CONFIG_WORKSHOP_NAME,
    };
    esp_http_client_handle_t client = esp_http_client_init(&config);

    if (esp_http_client_open(client, 0) == ESP_OK && esp_http_client_fetch_headers(client) >= 0) {
        int len = esp_http_client_read_response(client, body, sizeof(body) - 1);
        ESP_LOGI(TAG, "Status %d", esp_http_client_get_status_code(client));
        ESP_LOGI(TAG, "Response: %.*s", len > 0 ? len : 0, body);
    } else {
        ESP_LOGE(TAG, "No connection to %s", config.url);
    }
    esp_http_client_cleanup(client);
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
