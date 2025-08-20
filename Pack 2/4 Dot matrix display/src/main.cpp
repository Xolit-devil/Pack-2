#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
// DIN --> Pin 11
// CLK --> Pin 13
// CS  --> Pin 10
// Common for 4-in-1 kits:
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW   // try ICSTATION_HW if mirrored
#define MAX_DEVICES   4                     // four 8x8 matrices
#define CS_PIN        10                    // LOAD/CS pin

MD_Parola P = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);
int intensity=0;
void setup() {
  P.begin();
  P.setIntensity(intensity);        // 0..15 (start low)
  P.displayClear();
  P.displayText("HELLO", PA_CENTER, 50, 0, PA_OPENING_CURSOR, PA_FADE);
}

void loop() {
  if (P.displayAnimate()) {
    P.displayReset();
    intensity++;
    if (intensity > 15) intensity = 0; // wrap around
    P.setIntensity(intensity);
  }
}
/*
PA_NO_EFFECT – Text just appears instantly.




PA_PRINT – Prints the text without animation.

PA_SCROLL_UP – Scrolls text upward.

PA_SCROLL_DOWN – Scrolls text downward.

PA_SCROLL_LEFT – Scrolls text to the left.

PA_SCROLL_RIGHT – Scrolls text to the right.

PA_WIPE – Wipes text on from one side.

PA_WIPE_CURSOR – Wipes text with a cursor effect.

PA_OPENING – Text opens from center to edges.

PA_OPENING_CURSOR – Opening with a cursor.

PA_CLOSING – Text closes from edges to center.

PA_CLOSING_CURSOR – Closing with a cursor.





PA_SLICE – Text appears as vertical slices.

PA_MESH – Text appears in a mesh-like pattern.

PA_FADE – Fades text in/out (if supported by display).

PA_DISSOLVE – Dots appear/disappear randomly.

PA_BLINDS – Vertical blinds open/close.

PA_RANDOM – Random pixels fill text.

PA_SCAN_HORIZ – Horizontal scanning.

PA_SCAN_VERT – Vertical scanning.

PA_SCROLL_UP_LEFT – Scrolls up and to the left.

PA_SCROLL_UP_RIGHT – Scrolls up and to the right.

PA_SCROLL_DOWN_LEFT – Scrolls down and to the left.

PA_SCROLL_DOWN_RIGHT – Scrolls down and to the right




PA_GROW_UP – Text grows from bottom to top.

PA_GROW_DOWN – Text grows from top to bottom.

PA_ZOOM – Zooms text in or out.

PA_BOUNCE – Text bounces between edges.

PA_BOUNCE_2 – Alternate bounce effect.

PA_BLINK – Text blinks on/off.
*/



/*
P.setZone(0, 0, 1);  // zone 0 = first 2 modules
P.setZone(1, 2, 3);  // zone 1 = last 2 modules

P.displayZoneText(0, "HI", PA_CENTER, 100, 1000, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
P.displayZoneText(1, "BYE", PA_CENTER, 100, 1000, PA_BLINK, PA_BLINK);
*/