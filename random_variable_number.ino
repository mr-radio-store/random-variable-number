#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

//Use random variable to generate number between 0 and 9

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int xPos = 0;           // horizontal position

void setup() {
  Serial.begin(115200);

  if(!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)){
    Serial.println(F("OLED init failed"));
    while(true);
  }

  oled.clearDisplay();
  oled.setTextSize(3);          // large font
  oled.setTextColor(SSD1306_WHITE);

  randomSeed(analogRead(A0));
}

void loop() {
  int num = random(0, 10);

  // calculate vertical center
  int yPos = (SCREEN_HEIGHT - 8*3) / 2; // 8 pixels per char * text size 3

  // Serial output
  Serial.println(num);

  // OLED display
  oled.clearDisplay();
  oled.setCursor(xPos, yPos);
  oled.print(num);
  oled.display();

  // Move horizontally slower
  xPos += 1;                     // keep small increment for smooth movement
  if(xPos > SCREEN_WIDTH) xPos = -24; // reset left

  delay(150);                    // slower speed (increase delay)
}
