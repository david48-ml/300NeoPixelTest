//300 neopixel test with Arduino Nano //
//////////////////////
#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
  #include <avr/power.h>
#endif
//----------------------------------------------
#define PIN 6         // the output for leds stip
//----------------------------------------------
// Parameter 1 = number of pixels in strip
// Parameter 2 = Arduino pin number (most are valid)
// Parameter 3 = pixel type flags, add together as needed:
//   NEO_KHZ800  800 KHz bitstream (most NeoPixel products w/WS2812 LEDs)
//   NEO_KHZ400  400 KHz (classic 'v1' (not v2) FLORA pixels, WS2811 drivers)
//   NEO_GRB     Pixels are wired for GRB bitstream (most NeoPixel products)
//   NEO_RGB     Pixels are wired for RGB bitstream (v1 FLORA pixels, not v2)
//   NEO_RGBW    Pixels are wired for RGBW bitstream (NeoPixel RGBW products)
Adafruit_NeoPixel strip = Adafruit_NeoPixel(192, PIN, NEO_GRB + NEO_KHZ800);

// IMPORTANT: To reduce NeoPixel burnout risk, add 1000 uF capacitor across
// pixel power leads, add 300 - 500 Ohm resistor on first pixel's data input
// and minimize distance between Arduino and first pixel.  Avoid connecting
// on a live circuit...if you must, connect GND first.
unsigned myDelay = 5000;
unsigned LedBritnes = 250;
int i = 0;
int n = 0;
int x = 0;
/*---------------------------------------------------------------*/
void setup()
{
  strip.begin();
  strip.setBrightness(250);
  strip.show(); // Initialize all pixels to 'off'
  Serial.begin(9600);
}

void loop()
{ 
   for(i=0; i<strip.numPixels(); i++)
   {
    if      (n==0) strip.setPixelColor(i,80,120, 0);
    else if (n==1) strip.setPixelColor(i,255, 0, 0);
    else if (n==2) strip.setPixelColor(i,0, 255, 0);
    else if (n==3) strip.setPixelColor(i,0, 0, 255);
    else if (n==4)  { x=0; rainbow(1);}
    else if (n==5)  { x=0; breathe(0, 100, 255);}
    else if (n==6)  { sparkle(255, 255, 255);}
   }
   strip.show();
   delay(myDelay);
   if (n>6) n=0;
   else n++;
} 
void rainbow(uint8_t wait) 
{
 uint16_t i, j;
 while (x<=2)
 {
  for (j = 0; j < 256; j++) 
  {
    for (i = 0; i < strip.numPixels(); i++) 
    {
      strip.setPixelColor(i, Wheel((i + j) & 255));
    }
    strip.show();
    delay(wait * 1);
  }
  x++;
  Serial.print(n);
  Serial.print(" , ");
  Serial.println(x);
  Serial.println();
 }
}
void breathe(uint8_t r, uint8_t g, uint8_t b)
{
  uint16_t p;
  int lvl;
  while (x <= 2)
  {
    for (lvl = 0; lvl <= 255; lvl++) {
      for (p = 0; p < strip.numPixels(); p++)
        strip.setPixelColor(p, (r * lvl) >> 8, (g * lvl) >> 8, (b * lvl) >> 8);
      strip.show();
      delay(5);
    }
    for (lvl = 255; lvl >= 0; lvl--) {
      for (p = 0; p < strip.numPixels(); p++)
        strip.setPixelColor(p, (r * lvl) >> 8, (g * lvl) >> 8, (b * lvl) >> 8);
      strip.show();
      delay(5);
    }
    x++;
  }
}
void sparkle(uint8_t r, uint8_t g, uint8_t b)
{
  uint16_t p;
  for (int t = 0; t < 100; t++) {
    for (p = 0; p < strip.numPixels(); p++)
      strip.setPixelColor(p, 0, 0, 0);
    p = random(strip.numPixels());
    strip.setPixelColor(p, r, g, b);
    strip.show();
    delay(30);
  }
}
// Input a value 0 to 255 to get a color value.
// The colours are a transition r - g - b - back to r.
uint32_t Wheel(byte WheelPos) 
{
  WheelPos = 255 - WheelPos;
  if (WheelPos < 85) 
  {
    return strip.Color(255 - WheelPos * 3, 0, WheelPos * 3);
  }
  if (WheelPos < 170) 
  {
    WheelPos -= 85;
    return strip.Color(0, WheelPos * 3, 255 - WheelPos * 3);
  }
  WheelPos -= 170;
  return strip.Color(WheelPos * 3, 255 - WheelPos * 3, 0);
}

/*  for(uint16_t i=0; i<strip.numPixels(); i++)
  {
    strip.setPixelColor(i,255, 0, 0);
  }
    strip.show();
    delay(myDelay);
  for(uint16_t i=0; i<strip.numPixels(); i++)
  {
    strip.setPixelColor(i,0, 255, 0);
  }
    strip.show();
    delay(myDelay);
  for(uint16_t i=0; i<strip.numPixels(); i++)
  {
    strip.setPixelColor(i,0, 0, 255);
  }
    strip.show();
    delay(myDelay);*/
//   colorWipe(strip.Color(255, 255, 255), LedBritnes); // W
//   delay( myDelay );
//   colorWipe(strip.Color(255, 0, 0), LedBritnes);     // R
//   delay( myDelay );
//   colorWipe(strip.Color(0, 255, 0), LedBritnes);     // G
//   delay( myDelay );
//   colorWipe(strip.Color(0, 0, 255), LedBritnes);     // B
//   delay( myDelay );
//   rainbowCycle(10);
//   delay( myDelay );
//   rainbow(10);
/* 
  // Fill the dots one after the other with a color
void colorWipe(uint32_t c, uint8_t wait)
{
  for(uint16_t i=0; i<strip.numPixels(); i++)
  {
    strip.setPixelColor(i, c);
    strip.show();
    delay(10);
    //delay(wait*1);
}
// Slightly different, this makes the rainbow equally distributed throughout
void rainbowCycle(uint8_t wait) 
{
  uint16_t i, j;
  for (j = 0; j < 256 * 5; j++)        // 5 times
  { // 1 cycles of all colors on wheel
    for (i = 0; i < strip.numPixels(); i++) 
    {
      strip.setPixelColor(i, Wheel(((i * 256 / strip.numPixels()) + j) & 255));
    }
    strip.show();
    delay(wait * 3);
  }
}

/////////////////////////
void rainbow(uint8_t wait) 
{
  uint16_t i, j;
  for (j = 0; j < 256; j++) 
  {
    for (i = 0; i < strip.numPixels(); i++) 
    {
      strip.setPixelColor(i, Wheel((i + j) & 255));
    }
    strip.show();
    delay(wait * 5);
  }
}
// Input a value 0 to 255 to get a color value.
// The colours are a transition r - g - b - back to r.
uint32_t Wheel(byte WheelPos) 
{
  WheelPos = 255 - WheelPos;
  if (WheelPos < 85) 
  {
    return strip.Color(255 - WheelPos * 3, 0, WheelPos * 3);
  }
  if (WheelPos < 170) 
  {
    WheelPos -= 85;
    return strip.Color(0, WheelPos * 3, 255 - WheelPos * 3);
  }
  WheelPos -= 170;
  return strip.Color(WheelPos * 3, 255 - WheelPos * 3, 0);
}
*/
