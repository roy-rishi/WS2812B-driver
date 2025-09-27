/*
* Rishi Roy
* 06/06/2025
* Initialize the PWM module for WS2812B signal.
*/

#include "registers.h"
#include "pll.h"
#include "config.h"

void pwm_init() {
  volatile unsigned short delay = 0;
  RCGCTIMER |= 0x2; // enable GPTM 1
  delay++; delay++; // wait for effect
  RCGCGPIO |= 1 << 3; // enable Port D
  delay++; delay++; // wait for effect
  
  // GPIO PD2
  GPIOAFSEL_D |= 1 << 2; // PD2 controlled by peripheral
  GPIODEN_D |= 1 << 2; // PD2 digital enable
  GPIOPCTL_D |= (uint32_t) 0x3 << 8; // set T1CCP0 (Table 26-5)
  
  // set system frequency
  PLL_Init(SYS_CLK);
  
  // configure PWM
  GPTMCTL_1 &= ~((uint32_t) 1); // disable timer 1A
  GPTMCFG_1 |= 0x4;         // 16-bit mode
  GPTMTAMR_1 |= 1 << 3;     // enable PWM mode
  GPTMTAMR_1 |= 0x2;        // periodic mode
  GPTMCTL_1 |= 0x0 << 2;    // positive edge event
  GPTMTAMR_1 |= 1 << 9;     // enable capture event interrupt
  GPTMTAILR_1 = 0;          // clear
  GPTMTAILR_1 |= PERIOD;    // set 800 kHz period
  GPTMTAMATCHR_1 = 0;       // clear
  GPTMTAMATCHR_1 |= PERIOD; // duty cycle

  GPTMDMAEV_1 |= 1 << 2; // GPTM 1A capture event DMA trigger
}
