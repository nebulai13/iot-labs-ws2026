# The "main" component. esp_driver_gpio provides driver/gpio.h
# (ESP-IDF v5.3 and newer; on v5.0-v5.2 write REQUIRES driver instead).
idf_component_register(SRCS "main.c"
                       INCLUDE_DIRS "."
                       REQUIRES esp_driver_gpio)
