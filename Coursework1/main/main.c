#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include <waveformGen.h>

// GPIO Pins
#define DATA_PIN    GPIO_NUM_4
#define SYNC_PIN    GPIO_NUM_5
#define PB_ENABLE   GPIO_NUM_3
#define PB_SELECT   GPIO_NUM_2

// Main config
void app_main(void) {
    // GPIO configuration 
    gpio_config_t io_conf = {0};

    // DATA + SYNC outputs
    io_conf.pin_bit_mask = (1ULL << DATA_PIN) | (1ULL << SYNC_PIN);
    io_conf.mode = GPIO_MODE_OUTPUT;
    gpio_config(&io_conf);

    // Push buttons (inputs with pull-down)
    io_conf.pin_bit_mask = (1ULL << PB_ENABLE) | (1ULL << PB_SELECT);
    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.pull_down_en = GPIO_PULLDOWN_ENABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    gpio_config(&io_conf);

    // Initial states
    waveform_init(); 

    // Main loop 
    while (1) {
        handle_buttons();
        waveform_run();
    }
}