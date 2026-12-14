/*
 * adc_task.c - host input-voltage measurement and input power limit,
 * NXHOSTP 2.2.0.4 (HC32F460).
 *
 * Reconstructed from:
 *   Adc_Init          0x0002613E  queue, Timer0 trigger, DMA
 *   Adc_HwInit        0x00025F2A  ADC1, one analog input (port A pin 3, DDL pin mask 0x0008)
 *   Adc_DmaInit       0x00026032  DMA channel 3, 0x1C0 transfers
 *   Adc_DmaIrqHandler 0x00025FDE  averages 4 blocks, posts to the queue
 *   ADC_Task          0x000261B8
 *
 * Compared with 1.0.0.12 the host no longer measures several channels or its
 * own temperature here: it measures only the input voltage and uses it once,
 * after start-up, to pick the input power budget shared by the slave boards.
 * Thresholds below are exact; the role of port A pin 15 is inferred (it sits
 * next to the CH224K USB-PD sink controller on the screen board).
 */
#include <stdint.h>
#include "FreeRTOS.h"
#include "queue.h"

extern void     Filter_Update(void *f, uint16_t sample);   /* 0x00020C04 */
extern int32_t  Filter_Get(void *f);                       /* 0x00020BF8 */
extern uint8_t  Board_IsSingle(void);                      /* flag read via 0x0001A65A */
extern uint32_t g_startTicks;                              /* StartTask 10 ms counter */
extern void     PORT_SetBits(int port, uint16_t pins);     /* 0x00020F6C */
extern uint8_t  Settings_Option7(void);                    /* settings byte +7 */
extern volatile uint32_t g_inputPowerLimit_mW;             /* used by Charger_GetStatus */

typedef struct {
    uint8_t       decided;       /* +0x00 */
    uint16_t      avg;           /* +0x04 average of 4 DMA blocks */
    QueueHandle_t queue;         /* +0x0C */
    uint32_t      vin_mV;        /* +0x10 */
    uint32_t      ticksAtDecide; /* +0x14 */
    uint8_t       filter[16];    /* +0x6C exponential filter */
} HostAdc_t;
extern HostAdc_t g_hadc;

#define PORT_A      0
#define PIN_USB_SEL 0x8000u      /* port A pin 15: CH442E IN, high = USB data to MCU (inferred) */

/* 0x000261B8 */
void ADC_Task(void *arg)
{
    void *msg;
    (void)arg;
    for (;;) {
        while (xQueueReceive(g_hadc.queue, &msg, portMAX_DELAY) != pdTRUE) { }
        Filter_Update(g_hadc.filter, g_hadc.avg);
        /* 3.3 V reference, 12-bit ADC, 4.3:1 divider, result in mV (rounded) */
        uint64_t v = ((uint64_t)Filter_Get(g_hadc.filter) * 33000u >> 12) * 43u / 10u;
        g_hadc.vin_mV = (uint32_t)((v + 5u) / 10u);

        if (Board_IsSingle() == 0) {          /* multi-board units: USB data to MCU */
            PORT_SetBits(PORT_A, PIN_USB_SEL);
            continue;
        }
        if (g_hadc.decided)
            continue;
        g_hadc.ticksAtDecide = g_startTicks;
        if (g_hadc.ticksAtDecide <= 4000 && g_hadc.vin_mV <= 7000)
            continue;                          /* give the fast-charge chip up to 40 s */
        g_hadc.decided = 1;
        if (g_hadc.vin_mV <= 7000)
            PORT_SetBits(PORT_A, PIN_USB_SEL);

        uint32_t v_mV = g_hadc.vin_mV;
        if (v_mV >= 6001 && v_mV <= 9999)
            g_inputPowerLimit_mW = 18000;
        else if (v_mV >= 10001 && v_mV <= 12999)
            g_inputPowerLimit_mW = (Settings_Option7() != 1) ? 36000 : 18000;
        else
            g_inputPowerLimit_mW = 10000;
    }
}
