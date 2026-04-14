/*
mock T41
*/

#include <Arduino.h>

#include <SPI.h>
#include <RA8875.h>

#include "src\hardwareConfig.h"
#include "src\hardware.h"

#include "Display.h"

#include "debug.h"

#define TFT_CS                  5
#define TFT_MOSI                26
#define TFT_MISO                39
#define TFT_SCLK                27
#define TFT_RST                 255

RA8875 tft = RA8875(TFT_CS, TFT_RST, TFT_MOSI, TFT_SCLK, TFT_MISO);

const uint16_t gradient[] = {
  0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9,
  0x10, 0x1F, 0x11F, 0x19F, 0x23F, 0x2BF, 0x33F, 0x3BF, 0x43F, 0x4BF,
  0x53F, 0x5BF, 0x63F, 0x6BF, 0x73F, 0x7FE, 0x7FA, 0x7F5, 0x7F0, 0x7EB,
  0x7E6, 0x7E2, 0x17E0, 0x3FE0, 0x67E0, 0x8FE0, 0xB7E0, 0xD7E0, 0xFFE0, 0xFFC0,
  0xFF80, 0xFF20, 0xFEE0, 0xFE80, 0xFE40, 0xFDE0, 0xFDA0, 0xFD40, 0xFD00, 0xFCA0,
  0xFC60, 0xFC00, 0xFBC0, 0xFB60, 0xFB20, 0xFAC0, 0xFA80, 0xFA20, 0xF9E0, 0xF980,
  0xF940, 0xF8E0, 0xF8A0, 0xF840, 0xF800, 0xF802, 0xF804, 0xF806, 0xF808, 0xF80A,
  0xF80C, 0xF80E, 0xF810, 0xF812, 0xF814, 0xF816, 0xF818, 0xF81A, 0xF81C, 0xF81E,
  0xF81E, 0xF81E, 0xF81E, 0xF83E, 0xF83E, 0xF83E, 0xF83E, 0xF85E, 0xF85E, 0xF85E,
  0xF85E, 0xF87E, 0xF87E, 0xF83E, 0xF83E, 0xF83E, 0xF83E, 0xF85E, 0xF85E, 0xF85E,
  0xF85E, 0xF87E, 0xF87E, 0xF87E, 0xF87E, 0xF87E, 0xF87E, 0xF87E, 0xF87E, 0xF87E,
  0xF87E, 0xF87E, 0xF87E, 0xF87E, 0xF88F, 0xF88F, 0xF88F
};

FLASHMEM void Splash() {
  // 50 char max for 800x480 display with font scale = 1:
  //                     "          1         2         3         4"
  //                     "01234567890123456789012345678901234567890123456789";
  const char*line1Txt = "T41-EP";
  const char*line2Txt = "Version: "; // + VERSION
  const char*line3Txt = "By: Terrance Robertson, KN6ZDE";
  const char*line4Txt = "Based on design by: Al Peter, AC8GY and Jack Purdum, W8TEE";
  const char*line5Txt = "";
  //const char*line6Txt = "Property of:"; // line 7 MY_CALL

  ClearScreen();
  ShowSplash(line1Txt, line2Txt, line3Txt, line4Txt, line5Txt);
  delay(1000);
  ClearScreen();
}

void setup() {
  // set up display
  pinMode(TFT_MOSI, OUTPUT);
  digitalWrite(TFT_MOSI, HIGH);
  pinMode(TFT_SCLK, OUTPUT);
  digitalWrite(TFT_SCLK, HIGH);
  pinMode(TFT_CS, OUTPUT);
  digitalWrite(TFT_CS, HIGH);

  // *** is this setting the spi speed??? ***
  uint32_t iospeed_display = IOMUXC_PAD_DSE(3) | IOMUXC_PAD_SPEED(1);
  *(digital_pin_to_info_PGM + TFT_SCLK)->pad = iospeed_display;
  *(digital_pin_to_info_PGM + TFT_MOSI)->pad = iospeed_display;
  *(digital_pin_to_info_PGM + TFT_CS)->pad = iospeed_display;

  tft.begin(RA8875_800x480, 8, 20000000UL, 4000000UL);  // parameter list from library code

  //tft.begin(RA8875_800x480, 8);
  tft.setRotation(0);
  tft.useLayers(true);
  tft.layerEffect(OR);

  Splash();

#ifdef PROFILER_ACTIVE
  pinMode(PROFILER_PROCESS_PIN, OUTPUT);
  digitalWrite(PROFILER_PROCESS_PIN, LOW);
  pinMode(PROFILER_MAINLOOP_PIN, OUTPUT);
  digitalWrite(PROFILER_MAINLOOP_PIN, LOW);
  pinMode(PROFILER_DRAWFREQSPEC_PIN, OUTPUT);
  digitalWrite(PROFILER_DRAWFREQSPEC_PIN, LOW);
  pinMode(PROFILER_DRAWAUDIOSPEC_PIN, OUTPUT);
  digitalWrite(PROFILER_DRAWAUDIOSPEC_PIN, LOW);
  pinMode(PROFILER_FT8PROCESSBLOCK_PIN, OUTPUT);
  digitalWrite(PROFILER_FT8PROCESSBLOCK_PIN, LOW);
  pinMode(PROFILER_FT8GETDATA_PIN, OUTPUT);
  digitalWrite(PROFILER_FT8GETDATA_PIN, LOW);
  pinMode(PROFILER_FT8DECODE_PIN, OUTPUT);
  digitalWrite(PROFILER_FT8DECODE_PIN, LOW);
  pinMode(PROFILER_FT8_TX_PIN, OUTPUT);
  digitalWrite(PROFILER_FT8_TX_PIN, LOW);
#endif
}

#define SPECTRUM_RES 512
void loop()
{
  int data[SPECTRUM_RES];
  int yPlot, y1Plot;
  static int yOldPlot[SPECTRUM_RES] = {0};
  int wfGradIndex;
  uint16_t waterfall[SPECTRUM_RES];

  TOGGLEPROFILEPIN(PROFILER_MAINLOOP_PIN);

  SETPROFILEPIN(PROFILER_PROCESS_PIN);
  for (int i = 0; i < SPECTRUM_RES - 1; i++) {
    data[i] = random(25,225);
  }
  RESETPROFILEPIN(PROFILER_PROCESS_PIN);

  for (int i = 0; i < SPECTRUM_RES - 1; i++) {
    TOGGLEPROFILEPIN(PROFILER_DRAWFREQSPEC_PIN);

    yPlot = data[i];
    y1Plot = data[i+1];

    tft.drawLine(i, yOldPlot[i + 1], i, yOldPlot[i], RA8875_BLACK);
    tft.drawLine(i, y1Plot, i, yPlot, RA8875_YELLOW);

    wfGradIndex = -yPlot + 247 - 17;
    if(wfGradIndex < 0) wfGradIndex = 0;
    if(wfGradIndex > 116) wfGradIndex = 116;
    waterfall[i] = gradient[wfGradIndex];

    TOGGLEPROFILEPIN(PROFILER_FT8PROCESSBLOCK_PIN);
    tft.readStatus(); // this is blocking
    TOGGLEPROFILEPIN(PROFILER_FT8PROCESSBLOCK_PIN);

    if(i<250) {
      TOGGLEPROFILEPIN(PROFILER_DRAWAUDIOSPEC_PIN);
      tft.drawFastVLine(i+530, 225 - yOldPlot[i], yOldPlot[i], RA8875_BLACK);
      tft.drawFastVLine(i+530, 225 - yPlot, yPlot, RA8875_MAGENTA);

      TOGGLEPROFILEPIN(PROFILER_FT8GETDATA_PIN);
      tft.readStatus(); // this is blocking
      TOGGLEPROFILEPIN(PROFILER_FT8GETDATA_PIN);
    }

    yOldPlot[i] = yPlot;
  }

  yOldPlot[SPECTRUM_RES - 1] = y1Plot;

  tft.BTE_move(0, 250, SPECTRUM_RES, 230, 0, 250 + 1, 1, 2);
  TOGGLEPROFILEPIN(PROFILER_FT8PROCESSBLOCK_PIN);
  tft.readStatus(); // this is blocking
  TOGGLEPROFILEPIN(PROFILER_FT8PROCESSBLOCK_PIN);
  tft.BTE_move(0, 250, SPECTRUM_RES, 230, 0, 250 + 1, 2);
  TOGGLEPROFILEPIN(PROFILER_FT8GETDATA_PIN);
  tft.readStatus(); // this is blocking
  TOGGLEPROFILEPIN(PROFILER_FT8GETDATA_PIN);
  tft.writeRect(0, 250, SPECTRUM_RES, 1, waterfall);
}
