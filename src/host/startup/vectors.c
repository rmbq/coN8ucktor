/*
 * Host vector table (NXHOSTP 2.2.0.4), reconstructed from 0x00006000.
 * Target: HDSC HC32F460 (Cortex-M4F). IRQ000..IRQ127 are routed to any
 * peripheral source through the INTSEL registers (enIrqRegistration);
 * IRQ128..IRQ143 are the DDL's shared handlers.
 */
#include <stdint.h>

typedef void (*vector_t)(void);

void BusFault_Handler(void);
void DebugMon_Handler(void);
void HardFault_Handler(void);
void IRQ000_Handler(void);
void IRQ001_Handler(void);
void IRQ002_Handler(void);
void IRQ003_Handler(void);
void IRQ004_Handler(void);
void IRQ005_Handler(void);
void IRQ006_Handler(void);
void IRQ007_Handler(void);
void IRQ008_Handler(void);
void IRQ009_Handler(void);
void IRQ010_Handler(void);
void IRQ011_Handler(void);
void IRQ012_Handler(void);
void IRQ013_Handler(void);
void IRQ014_Handler(void);
void IRQ015_Handler(void);
void IRQ016_Handler(void);
void IRQ017_Handler(void);
void IRQ018_Handler(void);
void IRQ019_Handler(void);
void IRQ020_Handler(void);
void IRQ021_Handler(void);
void IRQ022_Handler(void);
void IRQ023_Handler(void);
void IRQ024_Handler(void);
void IRQ025_Handler(void);
void IRQ026_Handler(void);
void IRQ027_Handler(void);
void IRQ028_Handler(void);
void IRQ029_Handler(void);
void IRQ030_Handler(void);
void IRQ031_Handler(void);
void IRQ032_Handler(void);
void IRQ033_Handler(void);
void IRQ034_Handler(void);
void IRQ035_Handler(void);
void IRQ036_Handler(void);
void IRQ037_Handler(void);
void IRQ038_Handler(void);
void IRQ039_Handler(void);
void IRQ040_Handler(void);
void IRQ041_Handler(void);
void IRQ042_Handler(void);
void IRQ043_Handler(void);
void IRQ044_Handler(void);
void IRQ045_Handler(void);
void IRQ046_Handler(void);
void IRQ047_Handler(void);
void IRQ048_Handler(void);
void IRQ049_Handler(void);
void IRQ050_Handler(void);
void IRQ051_Handler(void);
void IRQ052_Handler(void);
void IRQ053_Handler(void);
void IRQ054_Handler(void);
void IRQ055_Handler(void);
void IRQ056_Handler(void);
void IRQ057_Handler(void);
void IRQ058_Handler(void);
void IRQ059_Handler(void);
void IRQ060_Handler(void);
void IRQ061_Handler(void);
void IRQ062_Handler(void);
void IRQ063_Handler(void);
void IRQ064_Handler(void);
void IRQ065_Handler(void);
void IRQ066_Handler(void);
void IRQ067_Handler(void);
void IRQ068_Handler(void);
void IRQ069_Handler(void);
void IRQ070_Handler(void);
void IRQ071_Handler(void);
void IRQ072_Handler(void);
void IRQ073_Handler(void);
void IRQ074_Handler(void);
void IRQ075_Handler(void);
void IRQ076_Handler(void);
void IRQ077_Handler(void);
void IRQ078_Handler(void);
void IRQ079_Handler(void);
void IRQ080_Handler(void);
void IRQ081_Handler(void);
void IRQ082_Handler(void);
void IRQ083_Handler(void);
void IRQ084_Handler(void);
void IRQ085_Handler(void);
void IRQ086_Handler(void);
void IRQ087_Handler(void);
void IRQ088_Handler(void);
void IRQ089_Handler(void);
void IRQ090_Handler(void);
void IRQ091_Handler(void);
void IRQ092_Handler(void);
void IRQ093_Handler(void);
void IRQ094_Handler(void);
void IRQ095_Handler(void);
void IRQ096_Handler(void);
void IRQ097_Handler(void);
void IRQ098_Handler(void);
void IRQ099_Handler(void);
void IRQ100_Handler(void);
void IRQ101_Handler(void);
void IRQ102_Handler(void);
void IRQ103_Handler(void);
void IRQ104_Handler(void);
void IRQ105_Handler(void);
void IRQ106_Handler(void);
void IRQ107_Handler(void);
void IRQ108_Handler(void);
void IRQ109_Handler(void);
void IRQ110_Handler(void);
void IRQ111_Handler(void);
void IRQ112_Handler(void);
void IRQ113_Handler(void);
void IRQ114_Handler(void);
void IRQ115_Handler(void);
void IRQ116_Handler(void);
void IRQ117_Handler(void);
void IRQ118_Handler(void);
void IRQ119_Handler(void);
void IRQ120_Handler(void);
void IRQ121_Handler(void);
void IRQ122_Handler(void);
void IRQ123_Handler(void);
void IRQ124_Handler(void);
void IRQ125_Handler(void);
void IRQ126_Handler(void);
void IRQ127_Handler(void);
void IRQ128_Handler(void);
void IRQ129_Handler(void);
void IRQ130_Handler(void);
void IRQ131_Handler(void);
void IRQ132_Handler(void);
void IRQ133_Handler(void);
void IRQ134_Handler(void);
void IRQ135_Handler(void);
void IRQ136_Handler(void);
void IRQ137_Handler(void);
void IRQ138_Handler(void);
void IRQ139_Handler(void);
void IRQ140_Handler(void);
void IRQ141_Handler(void);
void IRQ142_Handler(void);
void IRQ143_Handler(void);
void MemManage_Handler(void);
void NMI_Handler(void);
void PendSV_Handler(void);
void Reset_Handler(void);
void SVC_Handler(void);
void SysTick_Handler(void);
void UsageFault_Handler(void);

__attribute__((section(".isr_vector"), used))
const vector_t __Vectors[160] = {
    (vector_t)0x1FFFD6B0u, /* [0] initial MSP */
    Reset_Handler,                     /* [1] 0x00036FC1 */
    NMI_Handler,                       /* [2] 0x00027621 */
    HardFault_Handler,                 /* [3] 0x00027629 */
    MemManage_Handler,                 /* [4] 0x00027631 */
    BusFault_Handler,                  /* [5] 0x00027639 */
    UsageFault_Handler,                /* [6] 0x00027641 */
    (vector_t)0x00036E50u, /* [7] reserved slot -> image info table */
    (vector_t)0x00036E50u, /* [8] reserved slot -> image info table */
    (vector_t)0x00036E50u, /* [9] reserved slot -> image info table */
    (vector_t)0x00036E50u, /* [10] reserved slot -> image info table */
    SVC_Handler,                       /* [11] 0x00024F6D */
    DebugMon_Handler,                  /* [12] 0x00027649 */
    0,                                /* [13] reserved */
    PendSV_Handler,                    /* [14] 0x00024F15 */
    SysTick_Handler,                   /* [15] 0x00020891 */
    IRQ000_Handler,                    /* [16] 0x00027651 */
    IRQ001_Handler,                    /* [17] 0x0002765F */
    IRQ002_Handler,                    /* [18] 0x0002766D */
    IRQ003_Handler,                    /* [19] 0x0002767B */
    IRQ004_Handler,                    /* [20] 0x00027689 */
    IRQ005_Handler,                    /* [21] 0x00027697 */
    IRQ006_Handler,                    /* [22] 0x000276A5 */
    IRQ007_Handler,                    /* [23] 0x000276B3 */
    IRQ008_Handler,                    /* [24] 0x000276C1 */
    IRQ009_Handler,                    /* [25] 0x000276CF */
    IRQ010_Handler,                    /* [26] 0x000276DD */
    IRQ011_Handler,                    /* [27] 0x000276EB */
    IRQ012_Handler,                    /* [28] 0x000276F9 */
    IRQ013_Handler,                    /* [29] 0x00027707 */
    IRQ014_Handler,                    /* [30] 0x00027715 */
    IRQ015_Handler,                    /* [31] 0x00027723 */
    IRQ016_Handler,                    /* [32] 0x00027731 */
    IRQ017_Handler,                    /* [33] 0x0002773F */
    IRQ018_Handler,                    /* [34] 0x0002774D */
    IRQ019_Handler,                    /* [35] 0x0002775B */
    IRQ020_Handler,                    /* [36] 0x00027769 */
    IRQ021_Handler,                    /* [37] 0x00027777 */
    IRQ022_Handler,                    /* [38] 0x00027785 */
    IRQ023_Handler,                    /* [39] 0x00027793 */
    IRQ024_Handler,                    /* [40] 0x000277A1 */
    IRQ025_Handler,                    /* [41] 0x000277AF */
    IRQ026_Handler,                    /* [42] 0x000277BD */
    IRQ027_Handler,                    /* [43] 0x000277CB */
    IRQ028_Handler,                    /* [44] 0x000277D9 */
    IRQ029_Handler,                    /* [45] 0x000277E7 */
    IRQ030_Handler,                    /* [46] 0x000277F5 */
    IRQ031_Handler,                    /* [47] 0x00027803 */
    IRQ032_Handler,                    /* [48] 0x00027811 */
    IRQ033_Handler,                    /* [49] 0x00027821 */
    IRQ034_Handler,                    /* [50] 0x00027831 */
    IRQ035_Handler,                    /* [51] 0x00027841 */
    IRQ036_Handler,                    /* [52] 0x00027851 */
    IRQ037_Handler,                    /* [53] 0x00027861 */
    IRQ038_Handler,                    /* [54] 0x00027871 */
    IRQ039_Handler,                    /* [55] 0x00027881 */
    IRQ040_Handler,                    /* [56] 0x00027891 */
    IRQ041_Handler,                    /* [57] 0x000278A1 */
    IRQ042_Handler,                    /* [58] 0x000278B1 */
    IRQ043_Handler,                    /* [59] 0x000278C1 */
    IRQ044_Handler,                    /* [60] 0x000278D1 */
    IRQ045_Handler,                    /* [61] 0x000278E1 */
    IRQ046_Handler,                    /* [62] 0x000278F1 */
    IRQ047_Handler,                    /* [63] 0x00027901 */
    IRQ048_Handler,                    /* [64] 0x00027911 */
    IRQ049_Handler,                    /* [65] 0x00027921 */
    IRQ050_Handler,                    /* [66] 0x00027931 */
    IRQ051_Handler,                    /* [67] 0x00027941 */
    IRQ052_Handler,                    /* [68] 0x00027951 */
    IRQ053_Handler,                    /* [69] 0x00027961 */
    IRQ054_Handler,                    /* [70] 0x00027971 */
    IRQ055_Handler,                    /* [71] 0x00027981 */
    IRQ056_Handler,                    /* [72] 0x00027991 */
    IRQ057_Handler,                    /* [73] 0x000279A1 */
    IRQ058_Handler,                    /* [74] 0x000279B1 */
    IRQ059_Handler,                    /* [75] 0x000279C1 */
    IRQ060_Handler,                    /* [76] 0x000279D1 */
    IRQ061_Handler,                    /* [77] 0x000279E1 */
    IRQ062_Handler,                    /* [78] 0x000279F1 */
    IRQ063_Handler,                    /* [79] 0x00027A01 */
    IRQ064_Handler,                    /* [80] 0x00027A11 */
    IRQ065_Handler,                    /* [81] 0x00027A21 */
    IRQ066_Handler,                    /* [82] 0x00027A31 */
    IRQ067_Handler,                    /* [83] 0x00027A41 */
    IRQ068_Handler,                    /* [84] 0x00027A51 */
    IRQ069_Handler,                    /* [85] 0x00027A61 */
    IRQ070_Handler,                    /* [86] 0x00027A71 */
    IRQ071_Handler,                    /* [87] 0x00027A81 */
    IRQ072_Handler,                    /* [88] 0x00027A91 */
    IRQ073_Handler,                    /* [89] 0x00027AA1 */
    IRQ074_Handler,                    /* [90] 0x00027AB1 */
    IRQ075_Handler,                    /* [91] 0x00027AC1 */
    IRQ076_Handler,                    /* [92] 0x00027AD1 */
    IRQ077_Handler,                    /* [93] 0x00027AE1 */
    IRQ078_Handler,                    /* [94] 0x00027AF1 */
    IRQ079_Handler,                    /* [95] 0x00027B01 */
    IRQ080_Handler,                    /* [96] 0x00027B11 */
    IRQ081_Handler,                    /* [97] 0x00027B21 */
    IRQ082_Handler,                    /* [98] 0x00027B31 */
    IRQ083_Handler,                    /* [99] 0x00027B41 */
    IRQ084_Handler,                    /* [100] 0x00027B51 */
    IRQ085_Handler,                    /* [101] 0x00027B61 */
    IRQ086_Handler,                    /* [102] 0x00027B71 */
    IRQ087_Handler,                    /* [103] 0x00027B81 */
    IRQ088_Handler,                    /* [104] 0x00027B91 */
    IRQ089_Handler,                    /* [105] 0x00027BA1 */
    IRQ090_Handler,                    /* [106] 0x00027BAF */
    IRQ091_Handler,                    /* [107] 0x00027BBD */
    IRQ092_Handler,                    /* [108] 0x00027BCB */
    IRQ093_Handler,                    /* [109] 0x00027BD9 */
    IRQ094_Handler,                    /* [110] 0x00027BE7 */
    IRQ095_Handler,                    /* [111] 0x00027BF5 */
    IRQ096_Handler,                    /* [112] 0x00027C03 */
    IRQ097_Handler,                    /* [113] 0x00027C11 */
    IRQ098_Handler,                    /* [114] 0x00027C1F */
    IRQ099_Handler,                    /* [115] 0x00027C2D */
    IRQ100_Handler,                    /* [116] 0x00027C3B */
    IRQ101_Handler,                    /* [117] 0x00027C49 */
    IRQ102_Handler,                    /* [118] 0x00027C57 */
    IRQ103_Handler,                    /* [119] 0x00027C65 */
    IRQ104_Handler,                    /* [120] 0x00027C73 */
    IRQ105_Handler,                    /* [121] 0x00027C81 */
    IRQ106_Handler,                    /* [122] 0x00027C8F */
    IRQ107_Handler,                    /* [123] 0x00027C9D */
    IRQ108_Handler,                    /* [124] 0x00027CAB */
    IRQ109_Handler,                    /* [125] 0x00027CB9 */
    IRQ110_Handler,                    /* [126] 0x00027CC7 */
    IRQ111_Handler,                    /* [127] 0x00027CD5 */
    IRQ112_Handler,                    /* [128] 0x00027CE3 */
    IRQ113_Handler,                    /* [129] 0x00027CF1 */
    IRQ114_Handler,                    /* [130] 0x00027D01 */
    IRQ115_Handler,                    /* [131] 0x00027D11 */
    IRQ116_Handler,                    /* [132] 0x00027D1F */
    IRQ117_Handler,                    /* [133] 0x00027D31 */
    IRQ118_Handler,                    /* [134] 0x00027D3F */
    IRQ119_Handler,                    /* [135] 0x00027D4D */
    IRQ120_Handler,                    /* [136] 0x00027D5B */
    IRQ121_Handler,                    /* [137] 0x00027D69 */
    IRQ122_Handler,                    /* [138] 0x00027D77 */
    IRQ123_Handler,                    /* [139] 0x00027D85 */
    IRQ124_Handler,                    /* [140] 0x00027D93 */
    IRQ125_Handler,                    /* [141] 0x00027DA1 */
    IRQ126_Handler,                    /* [142] 0x00027DAF */
    IRQ127_Handler,                    /* [143] 0x00027DBD */
    IRQ128_Handler,                    /* [144] 0x00027DCB */
    IRQ129_Handler,                    /* [145] 0x00027F39 */
    IRQ130_Handler,                    /* [146] 0x00028173 */
    IRQ131_Handler,                    /* [147] 0x0002821B */
    IRQ132_Handler,                    /* [148] 0x000283FD */
    IRQ133_Handler,                    /* [149] 0x000370A1 */
    IRQ134_Handler,                    /* [150] 0x000370A5 */
    IRQ135_Handler,                    /* [151] 0x000370A9 */
    IRQ136_Handler,                    /* [152] 0x000284F1 */
    IRQ137_Handler,                    /* [153] 0x00028779 */
    IRQ138_Handler,                    /* [154] 0x000289C7 */
    IRQ139_Handler,                    /* [155] 0x00028BCD */
    IRQ140_Handler,                    /* [156] 0x00028CD5 */
    IRQ141_Handler,                    /* [157] 0x00028E5D */
    IRQ142_Handler,                    /* [158] 0x00028FF1 */
    IRQ143_Handler,                    /* [159] 0x000290A1 */
};
