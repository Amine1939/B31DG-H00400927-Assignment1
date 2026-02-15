  /*  B31DG - Assignment 1
      Surname: Laghr
  */

  // Production and Debug timing mode definitions
  #define PRODUCTION_MODE   // comment this out for DEBUG mode

  #ifdef PRODUCTION_MODE
    #define TIME_SCALE 1
  #else
    #define TIME_SCALE 1000
  #endif

  // Pin assignment
  #define DATA_PIN    4  // DATA output pin
  #define SYNC_PIN    5  // SYNC output pin
  #define PB_ENABLE   3  // Push button to enable/disable output
  #define PB_SELECT   2  // Push button to select waveform

  // Timing parameters (us) — Laghr
  #define A_TIME   (1200 * TIME_SCALE)   // a = L * 100 = 12 * 100 = 1200us
  #define B_TIME   (100  * TIME_SCALE)   // b = a * 100 = 1 * 100 = 100us
  #define C_PULSES 11                    // c = g + 4 = 7 + 4 = 11
  #define D_TIME   (4000 * TIME_SCALE)   // d = h * 500 = 8 * 500 = 4000us
  #define SYNC_ON  (50   * TIME_SCALE)   // Specified pulse width (50us)

  bool outputEnabled = false;  // Tracks if waveform output is enabled
  bool altWaveform = false;    // Tracks selected waveform type
  bool lastEnableBtn = LOW;    // Stores previous enable button state
  bool lastSelectBtn = LOW;    // Stores previous select button state

  void setup() {
    pinMode(DATA_PIN, OUTPUT);  // Set DATA pin as output
    pinMode(SYNC_PIN, OUTPUT);  // Set SYNC pin as output

    // Internal pull-down used here is not needed but included
    pinMode(PB_ENABLE, INPUT_PULLDOWN); // Set enable button to input with pull-down
    pinMode(PB_SELECT, INPUT_PULLDOWN); // Set select button to input with pull-down

    digitalWrite(DATA_PIN, LOW);  // DATA starts LOW
    digitalWrite(SYNC_PIN, LOW);  // SYNC starts LOW
  }

  void loop() {
    handleButtons();  // Check button state

    if (outputEnabled) {            // If waveform enabled
      generateSync();               // Generate SYNC pulse
      generateData();               // Generate DATA waveform
      delayMicroseconds(B_TIME);    // b delay after last pulse
      delayMicroseconds(D_TIME);    // d idle time until next SYNC pulse rising-edge
    }
  }

  void handleButtons() {
    bool enableBtn = digitalRead(PB_ENABLE);  // Read enable button
    bool selectBtn = digitalRead(PB_SELECT);  // Read select button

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
  void generateSync() {
    digitalWrite(SYNC_PIN, HIGH);  // Set SYNC pin to HIGH
    delayMicroseconds(SYNC_ON);    // Hold for SYNC_ON duration (50us)
    digitalWrite(SYNC_PIN, LOW);   // Set SYNC pin to LOW
  }

  // Waveform type selection using state variables
  void generateData() {
    if (altWaveform) {
      reversedWaveform();
    } else {
      normalWaveform();
    }
  }

  // Generate normal waveform
  void normalWaveform() {
    for (int n = 1; n <= C_PULSES; n++)  // Loop through pulses
    {
      unsigned long onTime;
      
      if (n == 1) {       // On the first pulse
        onTime = A_TIME;  // Ensures pulse on-time is of duration a (1200us)
      } else {
        // Calculation of subsequent pulse on-times
        onTime = A_TIME + ((n - 1) * SYNC_ON);
      }

      digitalWrite(DATA_PIN, HIGH);  // Set DATA to HIGH
      delayMicroseconds(onTime);     // Hold HIGH for on-time duration

      digitalWrite(DATA_PIN, LOW);   // Set DATA to LOW

      if (n < C_PULSES) {  // If not final pulse
        delayMicroseconds(B_TIME);  // Apply pulse OFF time
      }
    }
  }

  // Generate alternative (reversed) waveform
  void reversedWaveform() {
    for (int n = C_PULSES; n >= 1; n--)  // Loop backwards
    {
      unsigned long onTime;

      if (n == 1) {       // On last pulse (loop from 11 to 1)
        onTime = A_TIME;  // Ensures pulse on-time is of duration a (1200us)
      } else {
        // Calculation of subsequent pulse on-times
        onTime = A_TIME + ((n - 1) * SYNC_ON);
      }
      digitalWrite(DATA_PIN, HIGH);  // Set DATA to HIGH
      delayMicroseconds(onTime);     // Hold HIGH for on-time duration
      
      digitalWrite(DATA_PIN, LOW);   // Set DATA to LOW

      if (n > 1) {  // If not final pulse
        delayMicroseconds(B_TIME);  // Apply pulse OFF time
      }
    }
  }

