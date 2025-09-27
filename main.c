/*
* Rishi Roy
* 06/06/2025
* Demonstrate the WS2812B driver by setting NUM_LEDS
* to purple, with the 4th and 6th LED gold.
*/

#include <stdio.h>
#include <stdint.h>
#include "dma.h"
#include "pwm.h"
#include "registers.h"
#include "config.h"

LED led_data[NUM_LEDS];

int main(void) {
  dma_init();
  pwm_init();

  // fill with purple
  for (int i = 0; i < NUM_LEDS; i++) {
    led_data[i].r = 160;
    led_data[i].g = 30;
    led_data[i].b = 250;
  }
  // set 4th and 6th LED gold
  led_data[3].r = 235;
  led_data[3].g = 204;
  led_data[3].b = 52;
  led_data[5].r = 235;
  led_data[5].g = 204;
  led_data[5].b = 52;
  
  // write colors to LEDs
  led_write(led_data);

  while(1) {}
  return 0;
}
