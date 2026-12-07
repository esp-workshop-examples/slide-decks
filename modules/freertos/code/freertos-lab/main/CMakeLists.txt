idf_component_register(
    SRCS "main.c" "lab.c"
    PRIV_REQUIRES status_led esp_driver_gpio esp_event esp_timer
    INCLUDE_DIRS "."
)
