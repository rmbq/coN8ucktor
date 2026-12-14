#ifndef BSP_SLAVE_H
#define BSP_SLAVE_H

#include <stdint.h>

/* Call order: SBSP_ClockInit, SBSP_PowerSafeState, SBSP_GpioInit,
 * SBSP_PwmInit, SBSP_AdcPinsInit, SBSP_UartInit. */
void SBSP_ClockInit(void);
void SBSP_PowerSafeState(void);
void SBSP_MainPower(int on);            /* PD1, active low */
void SBSP_AuxOutput(int on);            /* PA6 */
void SBSP_GpioInit(void);
void SBSP_LedSet(unsigned slot, uint8_t bits);   /* bit0/bit1 = two LED colours */
void SBSP_LedScan(void);                         /* call every 1 ms */
int  SBSP_ChainIn(void);
void SBSP_ChainOut(int level);
void SBSP_MuxSelect(unsigned n);        /* 0..7 */
void SBSP_PwmInit(void);
void SBSP_SetCharge(unsigned slot, uint16_t compare);     /* 4800 = off */
void SBSP_SetDischarge(unsigned slot, uint16_t compare);  /* 0 = off */
void SBSP_AllStagesOff(void);
void SBSP_UartInit(void);
void SBSP_AdcPinsInit(void);

#endif
