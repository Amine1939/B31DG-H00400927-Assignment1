#include <stdio.h>  // Standard I/O library
#include "freertos/FreeRTOS.h"  // FREERTOS core definitions
#include "freertos/task.h"  // Task functions
#include "driver/gpio.h"    // ESP-IDF GPIO driver
#include <waveformGen.h>    // Include waveformGen header definitions

// GPIO Pins
#define DATA_PIN    GPIO_NUM_4  // DATA output pin
#define SYNC_PIN    GPIO_NUM_5  // SYNC output pin
#define PB_ENABLE   GPIO_NUM_3  // Enable Push-button pin
#define PB_SELECT   GPIO_NUM_2  // Waveform Select push-button pin

// Main config
void app_main(void) {
    // GPIO configuration 
    gpio_config_t io_conf = {0};

    // Select output pins
    io_conf.pin_bit_mask = (1ULL << DATA_PIN) | (1ULL << SYNC_PIN);
    io_conf.mode = GPIO_MODE_OUTPUT;  // Set as outputs 
    gpio_config(&io_conf);  // Apply configuration

    // Push buttons (inputs with pull-down)
    // Select input pins
    io_conf.pin_bit_mask = (1ULL << PB_ENABLE) | (1ULL << PB_SELECT);
    io_conf.mode = GPIO_MODE_INPUT;  // Set as inputs
    // Enable internal pull-down (not needed as external pull-downs are used but included)
    io_conf.pull_down_en = GPIO_PULLDOWN_ENABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;  // Disable pull-up
    gpio_config(&io_conf);  // Apply configuration

    // Initial states
    waveform_init(); 

    // Main loop 
    while (1) {
        handle_buttons();  // Button states
        waveform_run();    // Waveform Generation
    }
}