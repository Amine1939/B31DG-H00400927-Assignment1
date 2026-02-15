#include "waveformGen.h"  // Include waveformGen header definitions
#include "driver/gpio.h"  // ESP-IDF GPIO driver
#include "esp_rom_sys.h"  // ROM-based delay function (us)

// Pin assignment
#define DATA_PIN    GPIO_NUM_4  // DATA output pin
#define SYNC_PIN    GPIO_NUM_5  // SYNC output pin
#define PB_ENABLE   GPIO_NUM_3  // Push button to enable/disable output
#define PB_SELECT   GPIO_NUM_2  // Push button to select waveform

// Production and Debug timing mode definitions
#define PRODUCTION_MODE   // comment this out for DEBUG mode

#ifdef PRODUCTION_MODE
  #define TIME_SCALE 1 
#else
  #define TIME_SCALE 1000
#endif

// Global waveform timing parameters configuration (in microseconds)
waveform_t waveform = {
        .a_time = 1200 * TIME_SCALE,    // a = L * 100 = 12 * 100 = 1200us
        .b_time = 100 * TIME_SCALE,     // b = a * 100 = 1 * 100 = 100us
        .c_pulses = 11,                 // c = g + 4 = 7 + 4 = 11
        .d_time = 4000 * TIME_SCALE,    // d = h * 500 = 8 * 500 = 4000us
        .sync_time = 50 * TIME_SCALE,   // Specified pulse width (50us)
};

// Internal state variables
static bool outputEnabled = false;  // Tracks if waveform output is enabled
static bool altWaveform = false;    // Tracks selected waveform type
static bool lastEnableBtn = false;  // Stores previous enable button state
static bool lastSelectBtn = false;  // Stores previous select button state

// Private function declerations
static void generateSync(void);     // Generate SYNC pulse
static void generateData(void);     // Select waveform type
static void normalWaveform(void);   // Generate normal waveform
static void reversedWaveform(void); // Generate reversed waveform

// Initialise output pins to LOW
void waveform_init(void) {
    gpio_set_level(DATA_PIN, 0);    // DATA starts LOW
    gpio_set_level(SYNC_PIN, 0);    // SYNC starts LOW
}

// Read push-buttons and update system state
void handle_buttons(void) {
    bool enableBtn = gpio_get_level(PB_ENABLE);  // Read enable button
    bool selectBtn = gpio_get_level(PB_SELECT);  // Read select button

    // Toggle output state when button is pressed
    if (enableBtn && !lastEnableBtn) {
        outputEnabled = !outputEnabled;
    }
    // Toggle waveform type when button is pressed
    if (selectBtn && !lastSelectBtn) {
        altWaveform = !altWaveform;
    }
    lastEnableBtn = enableBtn;  // Store current enable state
    lastSelectBtn = selectBtn;  // Store current select state

}

// Execute one waveform cycle if enabled
void waveform_run(void) {
    if (!outputEnabled) // If output is disabled
        return; // Exit function

    generateSync(); // Generate SYNC pulse
    generateData(); // Generate DATA waveform
    esp_rom_delay_us((waveform.b_time + waveform.d_time));  // Pulse off-time + Idle time (b + d)
}

// Generate SYNC pylse function
static void generateSync(void) {
    gpio_set_level(SYNC_PIN, 1);  // Set SYNC pin to HIGH
    esp_rom_delay_us(waveform.sync_time);  // Hold for SYNC duration (50us)
    gpio_set_level(SYNC_PIN, 0);  // Set SYNC pin to LOW
}

// Waveform type selection
static void generateData(void) {
    if (!altWaveform)
        normalWaveform();
    else
        reversedWaveform();
}

// Generate normal waveform
static void normalWaveform(void) {
    for (int n = 1; n <= waveform.c_pulses; n++)  // Loop through pulses
    {   
        // Calculate subsequent pulse on-times
        unsigned int onTime =
            waveform.a_time + (n - 1) * waveform.sync_time;

        gpio_set_level(DATA_PIN, 1);  // Set DATA to HIGH
        esp_rom_delay_us(onTime);     // Hold HIGH for on-time duration 

        gpio_set_level(DATA_PIN, 0);  // Set DATA to LOW

        if (n < waveform.c_pulses) {  // If not final pulse
            esp_rom_delay_us(waveform.b_time);  // Apply pulse off-time
        }
    }
}

// Generate alternative (reversed) waveform
static void reversedWaveform(void) {
    for (int n = waveform.c_pulses; n >= 1; n--)  // Loop backwards
    {   
        // Start with n = 11 for on-time calculation
        unsigned int onTime =
            waveform.a_time + (n - 1) * waveform.sync_time;

        gpio_set_level(DATA_PIN, 1);  // Set DATA to HIGH
        esp_rom_delay_us(onTime);     // Hold HIGH for on-time duration

        gpio_set_level(DATA_PIN, 0);  // Set DATA to LOW

        if (n > 1) {  // If not final pulse
            esp_rom_delay_us(waveform.b_time);  // Apply pulse off-time
        }
    }
}