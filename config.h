/*
* Rishi Roy
* 06/06/2025
* Configure the WS2812B driver using these macros. Note that some
* macros have discrete ranges or rely on the value of another.
*/

#ifndef _CONF_H_
#define _CONF_H_

// ### LEDS ###
#define NUM_LEDS    10   // length of daisy-chained LEDs

// ### PWM ###
#define SYS_CLK    120  // (MHz)
#define PERIOD     150  // SYS_CLK / 800 kHz; (num. ticks)
#define ON_DUTY    50   // PERIOD - (2/3 * PERIOD); (num. ticks)
#define OFF_DUTY   100  // PERIOD - (1/3 * PERIOD); (num. ticks)

// ### DATA TYPES ###
typedef struct {
  char r;
  char g;
  char b;
} LED;

#endif
