#include "waveformGen.h"
#include "driver/gpio.h"
#include "esp_rom_sys.h"

// Pin assignment
#define DATA_PIN    GPIO_NUM_4
#define SYNC_PIN    GPIO_NUM_5
#define PB_ENABLE   GPIO_NUM_3
#define PB_SELECT   GPIO_NUM_2

#define DEBOUNCE 20

#define PRODUCTION_MODE   // comment this out for DEBUG mode

#ifdef PRODUCTION_MODE
  #define TIME_SCALE 1
#else
  #define TIME_SCALE 1000
#endif

waveform_t waveform = {
        .a_time = 1200 * TIME_SCALE,
        .b_time = 100 * TIME_SCALE,
        .c_pulses = 11,
        .d_time = 4000 * TIME_SCALE,
        .sync_time = 50 * TIME_SCALE,
};

static bool outputEnabled = false;
static bool altWaveform   = false;
static bool lastEnableBtn = false;
static bool lastSelectBtn = false;

static void generateSync(void);
static void generateData(void);
static void normalWaveform(void);
static void reversedWaveform(void);

void waveform_init(void) {
    gpio_set_level(DATA_PIN, 0);
    gpio_set_level(SYNC_PIN, 0);
}

void handle_buttons(void) {
    bool enableBtn = gpio_get_level(PB_ENABLE);
    bool selectBtn = gpio_get_level(PB_SELECT);

    if (enableBtn && !lastEnableBtn) {
        outputEnabled = !outputEnabled;
    }
    if (selectBtn && !lastSelectBtn) {
        altWaveform = !altWaveform;
    }
    lastEnableBtn = enableBtn;
    lastSelectBtn = selectBtn;

    //esp_rom_delay_us(DEBOUNCE);   // debounce
}

void waveform_run(void) {
    if (!outputEnabled)
        return;

    generateSync();
    generateData();
    esp_rom_delay_us((waveform.b_time + waveform.d_time) - 50); 
    //esp_rom_delay_us(waveform.d_time);
}

static void generateSync(void) {
    gpio_set_level(SYNC_PIN, 1);
    esp_rom_delay_us(waveform.sync_time);
    gpio_set_level(SYNC_PIN, 0);
}

static void generateData(void) {
    if (!altWaveform)
        normalWaveform();
    else
        reversedWaveform();
}

static void normalWaveform(void) {
    for (int n = 1; n <= waveform.c_pulses; n++)
    {
        unsigned int onTime =
            waveform.a_time + (n - 1) * waveform.sync_time;

        gpio_set_level(DATA_PIN, 1);
        esp_rom_delay_us(onTime);

        gpio_set_level(DATA_PIN, 0);
        if (n < waveform.c_pulses) {
            esp_rom_delay_us(waveform.b_time);
        }
    }
}

static void reversedWaveform(void) {
    for (int n = waveform.c_pulses; n >= 1; n--)
    {
        unsigned int onTime =
            waveform.a_time + (n - 1) * waveform.sync_time;

        gpio_set_level(DATA_PIN, 1);
        esp_rom_delay_us(onTime);

        gpio_set_level(DATA_PIN, 0);
        if (n > 1) {
            esp_rom_delay_us(waveform.b_time);
        }
    }
}