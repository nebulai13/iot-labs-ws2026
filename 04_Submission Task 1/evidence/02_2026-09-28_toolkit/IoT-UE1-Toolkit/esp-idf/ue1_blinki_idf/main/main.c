/*
  ue1_blinki_idf  -  2x short + 3x long with plain ESP-IDF (no Arduino layer)
  Target: esp32s3 (Seeed Studio XIAO ESP32S3)

  Same idea as the Arduino sketch, one level lower:
    pinMode()/digitalWrite()  ->  gpio_reset_pin()/gpio_set_direction()/gpio_set_level()
    delay(ms)                 ->  vTaskDelay(pdMS_TO_TICKS(ms))
    setup() + loop()          ->  app_main() with an endless while (1)
  ESP-IDF defaults to a 100 Hz FreeRTOS tick, so delays are rounded to 10 ms
  (the Arduino core is built with 1000 Hz).
*/
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

#define LED_GPIO       GPIO_NUM_21   // XIAO ESP32S3 user LED
#define LED_ON_LEVEL   0             // active-low: 0 = LED on
#define LED_OFF_LEVEL  1

#define UNIT_MS       200             // 1 unit in milliseconds
#define SHORT_MS      (1 * UNIT_MS)   // short flash
#define LONG_MS       (3 * UNIT_MS)   // long flash
#define GAP_MS        (1 * UNIT_MS)   // dark time after every flash
#define GROUP_GAP_MS  (2 * UNIT_MS)   // extra dark time between groups
#define PAUSE_MS      (9 * UNIT_MS)   // extra dark time before repeating

static const char *TAG = "ue1_blinki";

static void wait_ms(uint32_t ms)
{
    vTaskDelay(pdMS_TO_TICKS(ms));
}

static void repeat_flash(int n, uint32_t on_ms)
{
    for (int i = 0; i < n; i++) {
        gpio_set_level(LED_GPIO, LED_ON_LEVEL);
        wait_ms(on_ms);
        gpio_set_level(LED_GPIO, LED_OFF_LEVEL);
        wait_ms(GAP_MS);
    }
}

void app_main(void)
{
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_GPIO, LED_OFF_LEVEL);
    ESP_LOGI(TAG, "Blinking 2x short + 3x long on GPIO%d", LED_GPIO);

    while (1) {
        repeat_flash(2, SHORT_MS);          // 2x short
        wait_ms(GROUP_GAP_MS);
        repeat_flash(3, LONG_MS);           // 3x long
        wait_ms(PAUSE_MS);
    }
}
