/*
 * Slave vector table (NXSLAVE application), reconstructed from 0x08002800.
 * Target: GigaDevice GD32F3x0 (Cortex-M4), GD32F3x0 firmware library.
 * Only SysTick_Handler (1 ms scheduler tick) and DMA_Channel0_IRQHandler
 * (ADC scan complete, IRQ9) have bodies; every Default_IRQn_Handler is a
 * separate Keil startup stub (B .). IRQ names other than IRQ9 are not
 * assigned because the exact GD32F3x0 variant was not identified.
 */
#include <stdint.h>

typedef void (*vector_t)(void);

void BusFault_Handler(void);
void DMA_Channel0_IRQHandler(void);
void DebugMon_Handler(void);
void Default_IRQ0_Handler(void);
void Default_IRQ10_Handler(void);
void Default_IRQ11_Handler(void);
void Default_IRQ12_Handler(void);
void Default_IRQ13_Handler(void);
void Default_IRQ14_Handler(void);
void Default_IRQ15_Handler(void);
void Default_IRQ16_Handler(void);
void Default_IRQ17_Handler(void);
void Default_IRQ19_Handler(void);
void Default_IRQ1_Handler(void);
void Default_IRQ20_Handler(void);
void Default_IRQ21_Handler(void);
void Default_IRQ22_Handler(void);
void Default_IRQ23_Handler(void);
void Default_IRQ24_Handler(void);
void Default_IRQ25_Handler(void);
void Default_IRQ26_Handler(void);
void Default_IRQ27_Handler(void);
void Default_IRQ28_Handler(void);
void Default_IRQ2_Handler(void);
void Default_IRQ30_Handler(void);
void Default_IRQ32_Handler(void);
void Default_IRQ34_Handler(void);
void Default_IRQ35_Handler(void);
void Default_IRQ36_Handler(void);
void Default_IRQ37_Handler(void);
void Default_IRQ38_Handler(void);
void Default_IRQ3_Handler(void);
void Default_IRQ42_Handler(void);
void Default_IRQ43_Handler(void);
void Default_IRQ44_Handler(void);
void Default_IRQ45_Handler(void);
void Default_IRQ46_Handler(void);
void Default_IRQ47_Handler(void);
void Default_IRQ48_Handler(void);
void Default_IRQ4_Handler(void);
void Default_IRQ51_Handler(void);
void Default_IRQ5_Handler(void);
void Default_IRQ6_Handler(void);
void Default_IRQ70_Handler(void);
void Default_IRQ71_Handler(void);
void Default_IRQ72_Handler(void);
void Default_IRQ73_Handler(void);
void Default_IRQ7_Handler(void);
void Default_IRQ8_Handler(void);
void HardFault_Handler(void);
void MemManage_Handler(void);
void NMI_Handler(void);
void PendSV_Handler(void);
void Reset_Handler(void);
void SVC_Handler(void);
void SysTick_Handler(void);
void UsageFault_Handler(void);

__attribute__((section(".isr_vector"), used))
const vector_t __Vectors[90] = {
    (vector_t)0x20000678u, /* [0] initial MSP */
    Reset_Handler,                   /* [1] 0x0800A065 */
    NMI_Handler,                     /* [2] 0x0800A097 */
    HardFault_Handler,               /* [3] 0x0800A09B */
    MemManage_Handler,               /* [4] 0x0800A09F */
    BusFault_Handler,                /* [5] 0x0800A0A3 */
    UsageFault_Handler,              /* [6] 0x0800A0A7 */
    (vector_t)0x08009FE4u, /* [7] reserved slot -> NXSLAVE info table */
    (vector_t)0x08009FE4u, /* [8] reserved slot -> NXSLAVE info table */
    (vector_t)0x08009FE4u, /* [9] reserved slot -> NXSLAVE info table */
    (vector_t)0x08009FE4u, /* [10] reserved slot -> NXSLAVE info table */
    SVC_Handler,                     /* [11] 0x0800A0AB */
    DebugMon_Handler,                /* [12] 0x0800A0AF */
    0,                             /* [13] reserved */
    PendSV_Handler,                  /* [14] 0x0800A0B3 */
    SysTick_Handler,                 /* [15] 0x08009C6B */
    Default_IRQ0_Handler,            /* [16] IRQ0 0x0800A0B7 */
    Default_IRQ1_Handler,            /* [17] IRQ1 0x0800A0BB */
    Default_IRQ2_Handler,            /* [18] IRQ2 0x0800A0BF */
    Default_IRQ3_Handler,            /* [19] IRQ3 0x0800A0C3 */
    Default_IRQ4_Handler,            /* [20] IRQ4 0x0800A0C7 */
    Default_IRQ5_Handler,            /* [21] IRQ5 0x0800A0CB */
    Default_IRQ6_Handler,            /* [22] IRQ6 0x0800A0CF */
    Default_IRQ7_Handler,            /* [23] IRQ7 0x0800A0D3 */
    Default_IRQ8_Handler,            /* [24] IRQ8 0x0800A0D7 */
    DMA_Channel0_IRQHandler,         /* [25] IRQ9 0x080058F9 */
    Default_IRQ10_Handler,           /* [26] IRQ10 0x0800A0DB */
    Default_IRQ11_Handler,           /* [27] IRQ11 0x0800A0DF */
    Default_IRQ12_Handler,           /* [28] IRQ12 0x0800A0E3 */
    Default_IRQ13_Handler,           /* [29] IRQ13 0x0800A0E7 */
    Default_IRQ14_Handler,           /* [30] IRQ14 0x0800A0EB */
    Default_IRQ15_Handler,           /* [31] IRQ15 0x0800A0EF */
    Default_IRQ16_Handler,           /* [32] IRQ16 0x0800A0F3 */
    Default_IRQ17_Handler,           /* [33] IRQ17 0x0800A0F7 */
    0,                             /* [34] reserved */
    Default_IRQ19_Handler,           /* [35] IRQ19 0x0800A0FB */
    Default_IRQ20_Handler,           /* [36] IRQ20 0x0800A0FF */
    Default_IRQ21_Handler,           /* [37] IRQ21 0x0800A103 */
    Default_IRQ22_Handler,           /* [38] IRQ22 0x0800A107 */
    Default_IRQ23_Handler,           /* [39] IRQ23 0x0800A10B */
    Default_IRQ24_Handler,           /* [40] IRQ24 0x0800A10F */
    Default_IRQ25_Handler,           /* [41] IRQ25 0x0800A113 */
    Default_IRQ26_Handler,           /* [42] IRQ26 0x0800A117 */
    Default_IRQ27_Handler,           /* [43] IRQ27 0x0800A11B */
    Default_IRQ28_Handler,           /* [44] IRQ28 0x0800A11F */
    0,                             /* [45] reserved */
    Default_IRQ30_Handler,           /* [46] IRQ30 0x0800A123 */
    0,                             /* [47] reserved */
    Default_IRQ32_Handler,           /* [48] IRQ32 0x0800A127 */
    0,                             /* [49] reserved */
    Default_IRQ34_Handler,           /* [50] IRQ34 0x0800A12B */
    Default_IRQ35_Handler,           /* [51] IRQ35 0x0800A12F */
    Default_IRQ36_Handler,           /* [52] IRQ36 0x0800A133 */
    Default_IRQ37_Handler,           /* [53] IRQ37 0x0800A137 */
    Default_IRQ38_Handler,           /* [54] IRQ38 0x0800A13B */
    0,                             /* [55] reserved */
    0,                             /* [56] reserved */
    0,                             /* [57] reserved */
    Default_IRQ42_Handler,           /* [58] IRQ42 0x0800A13F */
    Default_IRQ43_Handler,           /* [59] IRQ43 0x0800A143 */
    Default_IRQ44_Handler,           /* [60] IRQ44 0x0800A147 */
    Default_IRQ45_Handler,           /* [61] IRQ45 0x0800A14B */
    Default_IRQ46_Handler,           /* [62] IRQ46 0x0800A14F */
    Default_IRQ47_Handler,           /* [63] IRQ47 0x0800A153 */
    Default_IRQ48_Handler,           /* [64] IRQ48 0x0800A157 */
    0,                             /* [65] reserved */
    0,                             /* [66] reserved */
    Default_IRQ51_Handler,           /* [67] IRQ51 0x0800A15B */
    0,                             /* [68] reserved */
    0,                             /* [69] reserved */
    0,                             /* [70] reserved */
    0,                             /* [71] reserved */
    0,                             /* [72] reserved */
    0,                             /* [73] reserved */
    0,                             /* [74] reserved */
    0,                             /* [75] reserved */
    0,                             /* [76] reserved */
    0,                             /* [77] reserved */
    0,                             /* [78] reserved */
    0,                             /* [79] reserved */
    0,                             /* [80] reserved */
    0,                             /* [81] reserved */
    0,                             /* [82] reserved */
    0,                             /* [83] reserved */
    0,                             /* [84] reserved */
    0,                             /* [85] reserved */
    Default_IRQ70_Handler,           /* [86] IRQ70 0x0800A15F */
    Default_IRQ71_Handler,           /* [87] IRQ71 0x0800A163 */
    Default_IRQ72_Handler,           /* [88] IRQ72 0x0800A167 */
    Default_IRQ73_Handler,           /* [89] IRQ73 0x0800A16B */
};
