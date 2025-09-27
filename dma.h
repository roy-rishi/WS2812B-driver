/*
* Rishi Roy
* 06/06/2025
* Functions to initialize the DMA and write to LEDs.
*/

#ifndef _DMA_H_
#define _DMA_H_

#include "config.h"

// Initialize DMA
void dma_init();

// Write data signal to LEDs. Once the duty cycle buffer
// is populated and the timer is started, the data signal
// is sent without the CPU.
void led_write(LED leds[]);

#endif
