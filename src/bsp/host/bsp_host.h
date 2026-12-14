#ifndef BSP_HOST_H
#define BSP_HOST_H

#include <stdint.h>

void     BSP_ClockInit(void);
void     BSP_GpioInit(int keep_swd);
void     BSP_LcdSpiInit(void);
void     BSP_PwmInit(void);
void     BSP_BacklightSet(uint16_t compare);   /* 0..BRD_PWM_PERIOD */
void     BSP_LedSet(uint16_t compare);         /* 0..BRD_PWM_PERIOD */
void     BSP_Buzzer(uint16_t period, int on);  /* TMRA3 ticks at PCLK1/64 */
int      BSP_KeyPressed(void);
void     BSP_ChainOutEnable(void);
void     BSP_PcUartInit(void);                 /* uses SWD pins PA13/PA14 */
void     BSP_SlaveUartInit(void);
void     BSP_UsbPinsInit(void);
void     BSP_VinInit(void);
uint32_t BSP_VinRead_mV(void);
void     BSP_RebootToBootloader(void);
void     BSP_WatchdogFeed(void);

#endif
