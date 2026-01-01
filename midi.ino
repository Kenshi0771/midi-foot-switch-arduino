#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <PinChangeInterrupt.h>
#include <EncButton.h>

// ========== Display Config ==========
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET   -1
#define OLED_ADDR    0x3C

// ========== Encoder/Button Config ==========
const uint8_t PIN_ENC_A     = 5;          // энкодер A (INT0)
const uint8_t PIN_ENC_B     = 6;          // энкодер B (INT1)
const uint8_t PIN_ENC_BTN   = 4;      // кнопка (INPUT_PULLUP)
const uint8_t PIN_FS_BTN    = 2;      // кнопка (INPUT_PULLUP)

// MIDI CC parameter
int16_t midiParam = 57;

// ====== Display instance ======
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
// ====== Encoder instance ======
EncButton enc(PIN_ENC_A, PIN_ENC_B, PIN_ENC_BTN, INPUT_PULLUP);
// ====== Button instance ======
Button footSwitch(PIN_FS_BTN);

void setup() {
  Serial.begin(31250);
  delay(50);
 
  pinMode(PIN_FS_BTN,   INPUT_PULLUP);

  if (display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    display.clearDisplay();
    display.setTextSize(4);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);

    display.println(F("Hello"));
    display.display();
    delay(700);
  }
}

inline void midiSend(uint8_t status, uint8_t data1, uint8_t data2) {
  Serial.write(status);
  Serial.write(data1 & 0x7F);
  Serial.write(data2 & 0x7F);
}

inline void midiCC(uint8_t ch1_16, uint8_t cc, uint8_t value) {
  uint8_t st = 0xB0 | ((ch1_16 - 1) & 0x0F);
  midiSend(st, cc, value);
}

bool editMode = false; 
bool needUpdateDisplay = true;

void loop() {
  enc.tick();
  footSwitch.tick();
  
  if(enc.left() && editMode) 
  {
    midiParam--;
    needUpdateDisplay = true;
  }

  if(enc.right() && editMode) 
  {
    midiParam++;
    needUpdateDisplay = true;
  }

  if(enc.press())
  {
    editMode = !editMode;
    needUpdateDisplay = true;
  }

  if(footSwitch.press())
  {
    midiCC(1, midiParam, 127); 
  }

  if(footSwitch.release())
  {
    midiCC(1, midiParam, 0); 
  }

  if(needUpdateDisplay)
  {
    needUpdateDisplay = false;

    display.clearDisplay();
    display.setCursor(0, 0);
    display.print(midiParam);

    if(editMode)
      display.print(F(" M"));

    display.display();
  }
}