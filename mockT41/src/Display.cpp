#include <Arduino.h>

#include "hardwareConfig.h"
#include "hardware.h"

#include "..\Display.h"
#include "Display.h"

// clear both layers of RA8875 display
FLASHMEM void ClearScreen() {
  tft.writeTo(L2);
  tft.clearMemory();
  tft.writeTo(L1);
  tft.clearMemory();
}

// *** TODO: accomodate NULL pointers ***
FLASHMEM void ShowSplash(const char*line1Txt, const char*line2Txt, const char*line3Txt, const char*line4Txt, const char*line5Txt) {
  int centerTxt;
  int line1_Y = YPIXELS / 10;
  int line2_Y = line1_Y + 100;
  int line3_Y = line2_Y + 50;
  int line4_Y = line3_Y + 150;
  int line5_Y = line4_Y + 40;
  //int line6_Y = YPIXELS / 2 + 110;
  //int line7_Y = line6_Y + 50;

  tft.fillWindow(RA8875_BLACK);

  tft.setFontScale(3);
  tft.setTextColor(RA8875_GREEN);
  centerTxt = (XPIXELS - strlen(line1Txt) * tft.getFontWidth()) / 2;
  tft.setCursor(centerTxt, line1_Y);
  tft.print(line1Txt);

  tft.setFontScale(1);
  tft.setTextColor(RA8875_YELLOW);
  centerTxt = (XPIXELS - (strlen(line2Txt) + strlen(VERSION)) * tft.getFontWidth()) / 2;
  tft.setCursor(centerTxt, line2_Y);
  tft.print("Version: ");
  tft.print(VERSION);

  centerTxt = (XPIXELS - strlen(line3Txt) * tft.getFontWidth()) / 2;
  tft.setCursor(centerTxt, line3_Y);
  tft.print(line3Txt);

  tft.setFontScale(0);
  tft.setTextColor(RA8875_WHITE);
  centerTxt = (XPIXELS - strlen(line4Txt) * tft.getFontWidth()) / 2;
  tft.setCursor(centerTxt, line4_Y);
  tft.print(line4Txt);
  centerTxt = (XPIXELS - strlen(line5Txt) * tft.getFontWidth()) / 2;
  tft.setCursor(centerTxt, line5_Y);
  tft.print(line5Txt);

/*
  tft.setFontScale(1);
  centerTxt = (XPIXELS - strlen(line6Txt) * tft.getFontWidth()) / 2;
  tft.setCursor(centerTxt, line6_Y);
  tft.print(line6Txt);

  tft.setTextColor(RA8875_GREEN);
  centerTxt = (XPIXELS - strlen(MY_CALL) * tft.getFontWidth()) / 2;
  tft.setCursor(centerTxt, line7_Y);
  tft.print(MY_CALL);
*/
  delay(1000);
  //delay(SPLASH_DELAY);
  tft.fillWindow(RA8875_BLACK);
}
