#ifndef WAVEFORM_H
#define WAVEFORM_H

#include "driver/gpio.h"
#include <stdbool.h>

typedef struct
{
    unsigned int a_time;
    unsigned int b_time;
    unsigned int c_pulses;
    unsigned int d_time;
    unsigned int sync_time;
} waveform_t;

// Public Methods
void waveform_init(void);
void handle_buttons(void);
void waveform_run(void);

// Waveform Configuration
extern waveform_t waveform;

#endif