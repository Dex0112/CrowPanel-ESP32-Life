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

void setup() {
  pinMode(27, OUTPUT);
  digitalWrite(27, HIGH); // backlight ON

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  splash();

  tft.setTextSize(4);
  tft.setTextColor(TFT_GREEN);

  b = make_board(w, h);
  char *glider_str = "1a/2a/aaa";
  load_board_str(&b, glider_str);

  //randomize_board(&b);

// void load_board_str(Board *b, char *str);
// void randomize_board(Board *b);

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
  // for(int x = 0; x < b.width; x++) {
  //   for(int y = 0; y < b.height; y++) {
  //     if((x+y)%2 == 0) {
  //       int _x = x * CELL_SIZE;
  //       int _y = y * CELL_SIZE;
  //       int s = CELL_SIZE;
  //       tft.fillRect(_x, _y, s, s, TFT_WHITE);
  //     }
  //   }
  // }

  // return;
  //tft.fillRect(100, 100, 20, 20, TFT_WHITE);
  //return;
 
  // EX: tft.fillRect(CELLXY * x, CELLXY * y, CELLXY, CELLXY, color);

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

  // tft.setCursor(100, 100);
  // tft.println(w);
  // tft.setCursor(100, 200);
  // tft.println(h);

  simulation_step(&b);

  delay(1000);
}
