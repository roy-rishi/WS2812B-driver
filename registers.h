/*
* Rishi Roy
* 06/06/2025
* Registers used throughout the project.
*/

#ifndef _REGISTERS_H_
#define _REGISTERS_H_

// ### DMA ###
#define RCGCDMA *((volatile uint32_t *) 0x400FE60C)
#define DMACFG  *((volatile uint32_t *) 0x400FF004)
#define DMACTLBASE *((volatile uint32_t *) 0x400FF008)
#define DMAPRIOCLR *((volatile uint32_t *) 0x400FF03C)
#define DMAALTCLR *((volatile uint32_t *) 0x400FF034)
#define DMAUSEBURSTCLR *((volatile uint32_t *) 0x400FF01C)
#define DMAREQMASKCLR *((volatile uint32_t *) 0x400FF024)
#define DMAENASET *((volatile uint32_t *) 0x400FF028)
#define DMASWREQ *((volatile uint32_t *) 0x400FF014)
#define DMACHMAP2 *((volatile uint32_t *) 0x400FF518)

// ### GPTM ###
#define RCGCTIMER *((volatile uint32_t *) 0x400FE604)
#define GPTMCFG_1 *((volatile uint32_t *) 0x40031000)
#define GPTMTAMR_1 *((volatile uint32_t *) 0x40031004)
#define GPTMDMAEV_1 *((volatile uint32_t *) 0x4003106C)
#define GPTMTAILR_1 *((volatile uint32_t *) 0x40031028)
#define GPTMCTL_1 *((volatile uint32_t *) 0x4003100C)
#define GPTMTAMATCHR_1 *((volatile uint32_t *) 0x40031030)

// ### GPIO ###
#define RCGCGPIO *((volatile uint32_t *) 0x400FE608)
#define GPIOAFSEL_D *((volatile uint32_t *) 0x4005B420)
#define GPIODEN_D *((volatile uint32_t *) 0x4005B51C)
#define GPIOPCTL_D *((volatile uint32_t *) 0x4005B52C)

#endif
