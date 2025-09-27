/*
* Rishi Roy
* 06/06/2025
* Functions to initialize the DMA and write to LEDs.
*/

#include <stdalign.h>
#include <stdint.h>
#include <stdio.h>
#include "registers.h"
#include "config.h"
#include "pwm.h"

#define CHANNEL 20 // GPTimer 1A assignment
#define BUF_LEN (NUM_LEDS * 3 * 8 + 1)

typedef struct {
  uint32_t* src_end;
  uint32_t* dest_end;
  uint32_t  control_word;
  uint32_t  unused;
} ControlTableEntry;

// 1024 byte aligned channel control table
alignas(1024) ControlTableEntry ch_control_table[32];
// source buffer for timer match values
alignas(16) uint16_t src_buffer[BUF_LEN];

void dma_init() {
  volatile unsigned short delay = 0;
  RCGCDMA |= 1;     // enable DMA module
  delay++; delay++; // wait for effect

  // config.
  DMACFG |= 1;  // enable DMA controller
  DMACTLBASE |= (uint32_t) ch_control_table; // set channel control table location
  DMAPRIOCLR |= 1 << CHANNEL; // use default priority
  DMAALTCLR |= 1 << CHANNEL; // use primary control structure
  DMAUSEBURSTCLR |= 1 << CHANNEL; // respond to single & burst requests
  DMACHMAP2 |= 0x0 << 16; // assign GPTimer 1A
  DMAREQMASKCLR |= 1 << CHANNEL; // recognize requests
  
  // set src. and dest. pointers
  ch_control_table[CHANNEL].src_end = (uint32_t*) (src_buffer + BUF_LEN - 1);
  ch_control_table[CHANNEL].dest_end = (uint32_t *) 0x40031030;

  // set control word
  uint32_t control_word = 0;
  control_word |= 0x3 << 30; // no dest. address increment
  control_word |= 0x1 << 28; // 16-bit dest. data size // TODO: check (must match src. data size tho)
  control_word |= 0x1 << 26; // 16-bit src. address increment
  control_word |= 0x1 << 24; // 16-bit src. data size
  control_word |= 0x0 << 14; // arbitrates after each transfer
  control_word |= (BUF_LEN - 1) << 4; // num. total transfer items - 1
  control_word |= 0x0;       // stop transfer mode (ready to start)
  ch_control_table[CHANNEL].control_word = control_word;
}

void led_write(LED leds[]) {
  int buf_index = 0;
  // Populate buffer with timer match values in GRB color order 
  // and in reverse bit order per color channel per LED
  for (char i = 0; i < NUM_LEDS; i++) {
    LED curr_led = leds[i];
    // green
    for (char mask = 1 << 7; mask > 0; mask = mask >> 1) {
      src_buffer[buf_index++] = (curr_led.g & mask) ? ON_DUTY : OFF_DUTY;
    }
    // red
    for (char mask = 1 << 7; mask > 0; mask = mask >> 1) {
      src_buffer[buf_index++] = (curr_led.r & mask) ? ON_DUTY : OFF_DUTY;
    }
    // blue
    for (char mask = 1 << 7; mask > 0; mask = mask >> 1) {
      src_buffer[buf_index++] = (curr_led.b & mask) ? ON_DUTY : OFF_DUTY;
    }
  }
  // set PWM duty to 0% to send res signal
  src_buffer[buf_index] = PERIOD;

  // begin transfer
  ch_control_table[CHANNEL].control_word |= 1; // use basic transfer mode
  DMAENASET |= 1 << CHANNEL; // enable channel
  GPTMCTL_1 |= 1; // enable timer 1A
}
