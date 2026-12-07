idf_component_register(
    SRCS "main.c"
    PRIV_REQUIRES status_led wifi_connect esp_driver_gpio
    INCLUDE_DIRS "."
)
