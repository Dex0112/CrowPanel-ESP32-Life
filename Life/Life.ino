#include <TFT_eSPI.h>
#include <SPI.h>
#include <stdbool.h>

TFT_eSPI tft = TFT_eSPI();

extern "C" {
#include "life_game.h"
}

#define SCREEN_W 320
#define SCREEN_H 240

#define CELL_SIZE 20

int w = SCREEN_W / CELL_SIZE;
int h = SCREEN_H / CELL_SIZE;

Board b;

uint16_t calData[5] = { 189, 3416, 359, 3439, 1 };

void setup() {
  Serial.begin(115200);

  pinMode(27, OUTPUT);
  digitalWrite(27, HIGH); // backlight ON

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  splash();

  tft.setTouch( calData );

  tft.setTextSize(4);
  tft.setTextColor(TFT_GREEN);

  randomize_board(&b, random());
  b = make_board(w, h);

  randomSeed(micros());
  // char *glider_str = "1a/2a/aaa";
  // load_board_str(&b, glider_str);
  
  randomize_board(&b, random());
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

void display_board(Board b) {
  uint16_t alive_color = TFT_GREEN;
  uint16_t dead_color = TFT_BLACK;
  
  for(int x = 0; x < b.width; x++) {
    for(int y = 0; y < b.height; y++) {
      int _x = x * CELL_SIZE;
      int _y = y * CELL_SIZE;
      int s = CELL_SIZE;

      uint16_t color;

      if(b.grid[y][x]) {
        color = alive_color;
      } else {
        color = dead_color;
      }

      tft.fillRect(_x, _y, s, s, color); 
    }
  }
}

void loop() {
  tft.fillScreen(TFT_BLACK);
  display_board(b);

  simulation_step(&b);

  if(b.steps % 50 == 0) {
    randomize_board(&b, random());
    tft.fillScreen(TFT_WHITE);
  }

  uint16_t x = 0, y = 0;

  if(tft.getTouch(&x, &y)) {
    int s = CELL_SIZE;
    int ss = CELL_SIZE / 2;
    tft.fillRect(x - ss, y - ss, s, s, TFT_RED); 
    Serial.print(x);
    Serial.print(", ");
    Serial.println(y);
  }

  delay(250);
}
