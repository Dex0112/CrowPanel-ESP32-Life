#include <TFT_eSPI.h>
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();

extern "C" {
#include "life_game.h"
}

void setup() {
  pinMode(27, OUTPUT);
  digitalWrite(27, HIGH); // backlight ON

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  splash();
}

void splash() {
  //Display a simple splash screen
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(40, 5);
  tft.println(F("Arduino"));
  tft.setCursor(35, 25);
  tft.println(F("Cellular"));
  tft.setCursor(35, 45);
  tft.println(F("Automata"));

  delay(1000);

  tft.fillScreen(TFT_BLACK);
}

void loop() {
  tft.fillScreen(TFT_BLACK);

  tft.fillRect(80, 60, 20, 20, TFT_WHITE);

  tft.setCursor(100, 100);

  Board b = make_board(10, 11);

  tft.println(b.width);
  tft.setCursor(100, 200);
  tft.println(b.height);
}
