#ifndef UI_ELEMENTS_H
#define UI_ELEMENTS_H

#include "common_definitions.h"

// =====================================================
// DISPLAY ABSTRACTION LAYER
// All display operations should go through these functions
// This allows easy migration between TFT_eSPI and Arduino_GFX
// =====================================================

// Core display functions
void uiInit();
void uiSetRotation(int rotation);
void uiFillScreen(uint16_t color);
void uiSetTextColor(uint16_t fgColor, uint16_t bgColor = 0xFFFF);

// Drawing primitives
void uiDrawPixel(int x, int y, uint16_t color);
void uiDrawLine(int x1, int y1, int x2, int y2, uint16_t color);
void uiDrawFastHLine(int x, int y, int w, uint16_t color);
void uiDrawFastVLine(int x, int y, int h, uint16_t color);
void uiDrawRect(int x, int y, int w, int h, uint16_t color);
void uiFillRect(int x, int y, int w, int h, uint16_t color);
void uiDrawCircle(int x, int y, int r, uint16_t color);
void uiFillCircle(int x, int y, int r, uint16_t color);
void uiDrawRoundRect(int x, int y, int w, int h, int r, uint16_t color);
void uiFillRoundRect(int x, int y, int w, int h, int r, uint16_t color);

// Text functions
void uiDrawString(String text, int x, int y, int font);
void uiDrawCentreString(String text, int x, int y, int font);

// =====================================================
// HIGH-LEVEL UI COMPONENTS
// =====================================================

// UI function declarations
void updateTouch();
void updateStatus();
bool isButtonPressed(int x, int y, int w, int h);
void drawRoundButton(int x, int y, int w, int h, String text, uint16_t color, bool pressed = false);
void drawHeader(String title, String subtitle = "");
void exitToMenu();

// =====================================================
// UI IMPLEMENTATIONS
// =====================================================

void updateTouch() {
  touch.wasPressed = touch.isPressed;
  touch.isPressed = ts.tirqTouched() && ts.touched();
  touch.justPressed = touch.isPressed && !touch.wasPressed;
  touch.justReleased = !touch.isPressed && touch.wasPressed;
  
  if (touch.isPressed) {
    TS_Point p = ts.getPoint();
    touch.x = map(p.x, 200, 3700, 0, 320);
    touch.y = map(p.y, 240, 3800, 0, 240);
  }
}

bool isButtonPressed(int x, int y, int w, int h) {
  return touch.x >= x && touch.x <= x + w && touch.y >= y && touch.y <= y + h;
}

void drawRoundButton(int x, int y, int w, int h, String text, uint16_t color, bool pressed) {
  uint16_t bgColor = pressed ? color : THEME_SURFACE;
  uint16_t borderColor = color;
  uint16_t textColor = pressed ? THEME_BG : color;
  
  uiFillRoundRect(x, y, w, h, 8, bgColor);
  uiDrawRoundRect(x, y, w, h, 8, borderColor);
  uiDrawRoundRect(x+1, y+1, w-2, h-2, 7, borderColor);
  
  uiSetTextColor(textColor, bgColor);
  uiDrawCentreString(text, x + w/2, y + h/2 - 8, 2);
}

void drawHeader(String title, String subtitle) {
  uiFillRect(0, 0, 320, 45, THEME_SURFACE);
  uiDrawFastHLine(0, 45, 320, THEME_PRIMARY);
  
  uiSetTextColor(THEME_TEXT, THEME_SURFACE);
  uiDrawCentreString(title, 160, 8, 4);
  
  if (subtitle.length() > 0) {
    uiSetTextColor(THEME_TEXT_DIM, THEME_SURFACE);
    uiDrawCentreString(subtitle, 160, 28, 2);
  }
  
  drawRoundButton(10, 10, 50, 25, "BACK", THEME_ERROR);
}

void updateStatus() {
  // Status bar removed - no more BLE connection alerts on every screen
}

#endif