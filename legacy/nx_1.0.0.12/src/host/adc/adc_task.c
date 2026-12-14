/*
 * adc_task.c - host analog measurement path.
 *
 * Reconstructed from:
 *   ADC_DMA_Init             0x0802354A
 *   DMA1_Channel1_IRQHandler 0x08023506
 *   ADC_Task                 0x0802355A
 *
 * ADC1 scans 7 channels (sample time 239.5 cycles), triggered by TIM8 TRGO
 * (ADC_ExternalTrigConv_Ext_IT11_TIM8_TRGO). DMA1 channel 1 runs in circular
 * mode over 14 half-words (2 scans), with half- and full-transfer interrupts.
 * The ISR accumulates 10 scans, averages them and posts a pointer to the
 * averages to a FreeRTOS queue. ADC_Task converts them to engineering units.
 */
#include <stdint.h>
#include <string.h>
#include "FreeRTOS.h"
#include "queue.h"
#include "stm32f10x.h"

enum {                     /* scan order (ADC_RegularChannelConfig rank 1..7) */
    AIN_CH0 = 0,           /* ADC_Channel_0  (PA0)  - input voltage, 4.3:1 divider */
    AIN_CH4,               /* ADC_Channel_4  (PA4)                                */
    AIN_CH5,               /* ADC_Channel_5  (PA5)                                */
    AIN_CH10,              /* ADC_Channel_10 (PC0)  - read elsewhere              */
    AIN_CH11,              /* ADC_Channel_11 (PC1)  - read elsewhere              */
    AIN_TEMP,              /* ADC_Channel_16 internal temperature sensor          */
    AIN_VREF,              /* ADC_Channel_17 internal Vrefint (1.20 V)            */
    AIN_COUNT
};

#define ADC_AVG_SCANS  10u
#define VREFINT_x4095  4914000u   /* 1200 mV * 4095 */

typedef struct {                       /* RAM at 0x20000A14 */
    int8_t        mcuTempC;            /* +0x00 */
    uint32_t      avg[AIN_COUNT];      /* +0x04 averages posted to the queue */
    uint32_t      scans;               /* +0x20 number of scans averaged */
    uint32_t      vinMv;               /* +0x24 */
    uint32_t      ch4Mv;               /* +0x28 */
    uint32_t      ch5Mv;               /* +0x2C */
    uint32_t      vddaMv;              /* +0x30 */
    QueueHandle_t queue;               /* +0x34 */
    uint32_t      acc[AIN_COUNT];      /* +0x38 running sums */
    uint32_t      nScans;              /* +0x54 */
} AdcState_t;

extern AdcState_t g_adc;
extern volatile uint16_t g_adcDmaBuf[2 * AIN_COUNT];

/* 0x08023506 */
void DMA1_Channel1_IRQHandler(void)
{
    const volatile uint16_t *half;
    BaseType_t woken = pdFALSE;
    uint32_t *msg;

    uint32_t isr = DMA1->ISR;                 /* read before clearing */
    DMA_ClearITPendingBit(DMA1_IT_GL1);
    if (isr & DMA1_IT_HT1)
        half = &g_adcDmaBuf[0];               /* first half complete  */
    else if (isr & DMA1_IT_TC1)
        half = &g_adcDmaBuf[AIN_COUNT];       /* second half complete */
    else
        return;

    g_adc.nScans++;
    for (unsigned i = 0; i < AIN_COUNT; i++)
        g_adc.acc[i] += half[i];

    if (g_adc.nScans >= ADC_AVG_SCANS) {
        g_adc.scans = g_adc.nScans;
        for (unsigned i = 0; i < AIN_COUNT; i++) {
            g_adc.avg[i] = g_adc.acc[i] / g_adc.nScans;
            g_adc.acc[i] = 0;
        }
        g_adc.nScans = 0;
        msg = g_adc.avg;
        xQueueSendFromISR(g_adc.queue, &msg, &woken);
        portYIELD_FROM_ISR(woken);
    }
}

/* 0x0802355A */
void ADC_Task(void *arg)
{
    uint32_t *msg;
    uint32_t s[AIN_COUNT + 1];
    (void)arg;

    for (;;) {
        while (xQueueReceive(g_adc.queue, &msg, portMAX_DELAY) != pdTRUE) { }
        memcpy(s, msg, sizeof s);                     /* __aeabi_memcpy4 */

        if (s[AIN_VREF] != 0)
            g_adc.vddaMv = VREFINT_x4095 / s[AIN_VREF];

        /* STM32F1 sensor: T = (1.42 V - Vsense) / 4.3 mV/C + 25 */
        g_adc.mcuTempC = (int8_t)((14200u - ((s[AIN_TEMP] * 33000u) >> 12)) / 43u + 25u);

        g_adc.vinMv = (g_adc.vddaMv * s[AIN_CH0] * 43u) / 10u >> 12;
        g_adc.ch4Mv = (g_adc.vddaMv * s[AIN_CH4]) >> 12;
        g_adc.ch5Mv = (g_adc.vddaMv * s[AIN_CH5]) >> 12;
    }
}
