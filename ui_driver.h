#ifndef UI_DRIVER_H
#define UI_DRIVER_H

// =====================================================
// DISPLAY DRIVER IMPLEMENTATION
// This file contains the actual implementation of the 
// UI abstraction layer functions defined in ui_elements.h
// =====================================================

// =====================================================
// CURRENT IMPLEMENTATION: TFT_eSPI
// To switch to Arduino_GFX:
// 1. Uncomment the ARDUINO_GFX section below
// 2. Comment out the TFT_eSPI section
// 3. Update common_definitions.h to use Arduino_GFX types
// =====================================================

// =====================================================
// TFT_eSPI IMPLEMENTATION (CURRENT)
// =====================================================
#ifdef USE_TFT_ESPI

void uiInit() {
  tft.init();
  tft.setRotation(1);
}

void uiSetRotation(int rotation) {
  tft.setRotation(rotation);
}

void uiFillScreen(uint16_t color) {
  tft.fillScreen(color);
}

void uiSetTextColor(uint16_t fgColor, uint16_t bgColor) {
  tft.setTextColor(fgColor, bgColor);
}

void uiDrawPixel(int x, int y, uint16_t color) {
  tft.drawPixel(x, y, color);
}

void uiDrawLine(int x1, int y1, int x2, int y2, uint16_t color) {
  tft.drawLine(x1, y1, x2, y2, color);
}

void uiDrawFastHLine(int x, int y, int w, uint16_t color) {
  tft.drawFastHLine(x, y, w, color);
}

void uiDrawFastVLine(int x, int y, int h, uint16_t color) {
  tft.drawFastVLine(x, y, h, color);
}

void uiDrawRect(int x, int y, int w, int h, uint16_t color) {
  tft.drawRect(x, y, w, h, color);
}

void uiFillRect(int x, int y, int w, int h, uint16_t color) {
  tft.fillRect(x, y, w, h, color);
}

void uiDrawCircle(int x, int y, int r, uint16_t color) {
  tft.drawCircle(x, y, r, color);
}

void uiFillCircle(int x, int y, int r, uint16_t color) {
  tft.fillCircle(x, y, r, color);
}

void uiDrawRoundRect(int x, int y, int w, int h, int r, uint16_t color) {
  tft.drawRoundRect(x, y, w, h, r, color);
}

void uiFillRoundRect(int x, int y, int w, int h, int r, uint16_t color) {
  tft.fillRoundRect(x, y, w, h, r, color);
}

void uiDrawString(String text, int x, int y, int font) {
  tft.drawString(text, x, y, font);
}

void uiDrawCentreString(String text, int x, int y, int font) {
  tft.drawCentreString(text, x, y, font);
}

#endif // USE_TFT_ESPI

// =====================================================
// ARDUINO_GFX IMPLEMENTATION (READY FOR MIGRATION)
// =====================================================
#ifdef USE_ARDUINO_GFX

#include <Arduino_GFX_Library.h>

// Note: You'll need to configure this for your specific display
// For CYD (Cheap Yellow Display) with ILI9341:
#define GFX_BL DF_GFX_BL  // Backlight pin
#define GFX_RST -1        // RST pin, -1 means share SPI CS

// Create the display object - adjust for your display type
// For CYD with ILI9341:
Arduino_ILI9341 *display = new Arduino_ILI9341(
  GFX_CS,   // CS pin
  GFX_DC,   // DC pin
  GFX_RST,  // RST pin
  GFX_BL,   // BL pin
  GFX_SCK,  // SCK pin
  GFX_MOSI, // MOSI pin
  GFX_MISO  // MISO pin
);

void uiInit() {
  display->begin();
  display->setRotation(1);
  display->fillScreen(BLACK);
}

void uiSetRotation(int rotation) {
  display->setRotation(rotation);
}

void uiFillScreen(uint16_t color) {
  display->fillScreen(color);
}

void uiSetTextColor(uint16_t fgColor, uint16_t bgColor) {
  display->setTextColor(fgColor, bgColor);
}

void uiDrawPixel(int x, int y, uint16_t color) {
  display->drawPixel(x, y, color);
}

void uiDrawLine(int x1, int y1, int x2, int y2, uint16_t color) {
  display->drawLine(x1, y1, x2, y2, color);
}

void uiDrawFastHLine(int x, int y, int w, uint16_t color) {
  display->drawFastHLine(x, y, w, color);
}

void uiDrawFastVLine(int x, int y, int h, uint16_t color) {
  display->drawFastVLine(x, y, h, color);
}

void uiDrawRect(int x, int y, int w, int h, uint16_t color) {
  display->drawRect(x, y, w, h, color);
}

void uiFillRect(int x, int y, int w, int h, uint16_t color) {
  display->fillRect(x, y, w, h, color);
}

void uiDrawCircle(int x, int y, int r, uint16_t color) {
  display->drawCircle(x, y, r, color);
}

void uiFillCircle(int x, int y, int r, uint16_t color) {
  display->fillCircle(x, y, r, color);
}

void uiDrawRoundRect(int x, int y, int w, int h, int r, uint16_t color) {
  display->drawRoundRect(x, y, w, h, r, color);
}

void uiFillRoundRect(int x, int y, int w, int h, int r, uint16_t color) {
  display->fillRoundRect(x, y, w, h, r, color);
}

void uiDrawString(String text, int x, int y, int font) {
  display->setCursor(x, y);
  display->print(text);
}

void uiDrawCentreString(String text, int x, int y, int font) {
  // Arduino_GFX doesn't have built-in center string, calculate manually
  int16_t x1, y1;
  uint16_t w, h;
  display->getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  display->setCursor(x - w/2, y);
  display->print(text);
}

#endif // USE_ARDUINO_GFX

#endif // UI_DRIVER_H
