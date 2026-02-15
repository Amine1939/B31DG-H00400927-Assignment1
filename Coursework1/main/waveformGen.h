#ifndef WAVEFORM_H  // Prevent multiple inclusions of this header
#define WAVEFORM_H

#include "driver/gpio.h" // ESP-IDF GPIO driver
#include <stdbool.h> // Boolean variable type support

// Structure holding all timing parameters for DATA waveform cycle
typedef struct
{
    unsigned int a_time;    // ON-time for first pulse (us)
    unsigned int b_time;    // OFF-time of each pulse (us)
    unsigned int c_pulses;  // Number of pulses in the waveform
    unsigned int d_time;    // Idle time after waveform (us)
    unsigned int sync_time; // SYNC pulse width (us)
} waveform_t;

// Public Methods
void waveform_init(void);   // Initialise waveform output states
void handle_buttons(void);  // Handle push buttons state changes
void waveform_run(void);    // Execute DATA waveform cycle

// Waveform Configuration
extern waveform_t waveform; // External declaration of struct

#endif