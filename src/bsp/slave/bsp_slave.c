/*
 * bsp_slave.c - board bring-up for the N Series power board (HC32F030),
 * written on the HDSC HC32F030 DDL ("Peripherals/src" in the vendor build).
 *
 * Order and values mirror NXSLAVEP 1.2.0.7: SystemClock_Init (0x8EC4),
 * Board_GpioInit (0x6F04), PowerHw_PwmInit (0x6010), HostUart_Init (0xA496),
 * Adc_Init (0x690E), PowerHw_SetChargePwm/SetDischargePwm (0x5F38/0x5F9E).
 * Struct field and enum names follow the HC32F030 DDL; adapt names to your
 * DDL version, keep the values.
 *
 * SAFETY: BSP_PowerSafeState() must run before the PWM timers start. The
 * charge compare is inverted (SBRD_CHARGE_OFF = 4800 = off).
 */
#include "ddl.h"
#include "gpio.h"
#include "bt.h"
#include "timer3.h"
#include "adt.h"
#include "uart.h"
#include "adc.h"
#include "board_slave.h"
#include "bsp_slave.h"

static void io_out(uint8_t port, uint8_t pin, int od, int level)
{
    stc_gpio_config_t c;
    DDL_ZERO_STRUCT(c);
    Gpio_WriteOutputIO((en_gpio_port_t)port, (en_gpio_pin_t)pin, level ? TRUE : FALSE);
    c.enDir = GpioDirOut;
    c.enDrv = od ? GpioDrvL : GpioDrvH;      /* vendor: open-drain pins use drive 1 */
    c.enPuPd = GpioNoPuPd;
    c.enOD  = od ? GpioOdEnable : GpioOdDisable;
    Gpio_Init((en_gpio_port_t)port, (en_gpio_pin_t)pin, &c);
}

static void io_af(uint8_t port, uint8_t pin, uint8_t af)
{
    stc_gpio_config_t c;
    DDL_ZERO_STRUCT(c);
    c.enDir = GpioDirOut;
    Gpio_Init((en_gpio_port_t)port, (en_gpio_pin_t)pin, &c);
    Gpio_SetAfMode((en_gpio_port_t)port, (en_gpio_pin_t)pin, (en_gpio_af_t)af);
}

/* ---- Clock: RCH 4 MHz -> PLL x12 = 48 MHz -------------------------------- */
void SBSP_ClockInit(void)
{
    stc_sysctrl_pll_config_t pll;
    stc_sysctrl_clk_config_t clk;
    DDL_ZERO_STRUCT(pll);
    DDL_ZERO_STRUCT(clk);

    Sysctrl_SetPeripheralGate(SysctrlPeripheralFlash, TRUE);
    Flash_WaitCycle(FlashWaitCycle1);                 /* before going above 24 MHz */
    Sysctrl_SetRCHTrim(SysctrlRchFreq4MHz);

    pll.enInFreq    = SysctrlPllInFreq4_6MHz;         /* binary: 0 */
    pll.enOutFreq   = SysctrlPllOutFreq36_48MHz;      /* binary: 4 */
    pll.enPllClkSrc = SysctrlPllRch;                  /* binary: 3 */
    pll.enPllMul    = SysctrlPllMul12;                /* binary: 12 */
    Sysctrl_SetPLLFreq(&pll);

    clk.enClkSrc  = SysctrlClkPLL;                    /* binary: 4 */
    clk.enHClkDiv = SysctrlHclkDiv1;
    clk.enPClkDiv = SysctrlPclkDiv1;
    Sysctrl_ClkInit(&clk);
}

/* ---- Safe state: power off, all PWM at "off" before timers run ---------- */
void SBSP_PowerSafeState(void)
{
    Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE);
    io_out(SBRD_MAIN_PWR_PORT, SBRD_MAIN_PWR_PIN, 0, 1);   /* PD1 high = main power OFF */
    io_out(SBRD_AUX_PORT, SBRD_AUX_PIN, 0, 0);             /* PA6 low */
}

void SBSP_MainPower(int on)
{
    Gpio_WriteOutputIO((en_gpio_port_t)SBRD_MAIN_PWR_PORT, (en_gpio_pin_t)SBRD_MAIN_PWR_PIN, on ? FALSE : TRUE);
}

void SBSP_AuxOutput(int on)
{
    Gpio_WriteOutputIO((en_gpio_port_t)SBRD_AUX_PORT, (en_gpio_pin_t)SBRD_AUX_PIN, on ? TRUE : FALSE);
}

/* ---- GPIO: indicators, chain, mux --------------------------------------- */
void SBSP_GpioInit(void)
{
    stc_gpio_config_t c;

    for (unsigned i = 0; i < 4u; i++) {
        io_out(SBRD_LED_COLS[i].port, SBRD_LED_COLS[i].pin, 0, 0);   /* column off */
        io_out(SBRD_LED_ROWS[i].port, SBRD_LED_ROWS[i].pin, 1, 1);   /* row off (open-drain high) */
    }

    io_out(SBRD_CHAIN_OUT_PORT, SBRD_CHAIN_OUT_PIN, 0, 0);
    io_out(SBRD_MUX_PORT, SBRD_MUX_A_PIN, 0, 0);
    io_out(SBRD_MUX_PORT, SBRD_MUX_B_PIN, 0, 0);
    io_out(SBRD_MUX_PORT, SBRD_MUX_C_PIN, 0, 0);

    DDL_ZERO_STRUCT(c);
    c.enDir  = GpioDirIn;
    c.enPuPd = GpioPd;                                   /* binary: 2 = pull-down (PD register) */
    Gpio_Init((en_gpio_port_t)SBRD_CHAIN_IN_PORT, (en_gpio_pin_t)SBRD_CHAIN_IN_PIN, &c);
}

/* LED state per slot: bit 0 and bit 1 = the two LED colours (lit when set). */
static volatile uint8_t s_led[8];
static uint8_t s_ledCol;

void SBSP_LedSet(unsigned slot, uint8_t bits)
{
    if (slot < 8u) s_led[slot] = bits & 3u;
}

/* Call every 1 ms (vendor: from SysTick). Mirrors Board_UpdateOutputs. */
void SBSP_LedScan(void)
{
    unsigned c = s_ledCol, i;
    for (i = 0; i < 4u; i++)
        Gpio_WriteOutputIO((en_gpio_port_t)SBRD_LED_COLS[i].port, (en_gpio_pin_t)SBRD_LED_COLS[i].pin, FALSE);
    for (i = 0; i < 4u; i++) {
        uint8_t bits = s_led[SBRD_LED_SLOT[c][i >> 1]];
        int lit = (bits >> (i & 1u)) & 1u;
        Gpio_WriteOutputIO((en_gpio_port_t)SBRD_LED_ROWS[i].port, (en_gpio_pin_t)SBRD_LED_ROWS[i].pin, lit ? FALSE : TRUE);
    }
    Gpio_WriteOutputIO((en_gpio_port_t)SBRD_LED_COLS[c].port, (en_gpio_pin_t)SBRD_LED_COLS[c].pin, TRUE);
    s_ledCol = (uint8_t)((c + 1u) & 3u);
}

int SBSP_ChainIn(void)
{
    return Gpio_GetInputIO((en_gpio_port_t)SBRD_CHAIN_IN_PORT, (en_gpio_pin_t)SBRD_CHAIN_IN_PIN) ? 1 : 0;
}

void SBSP_ChainOut(int level)
{
    Gpio_WriteOutputIO((en_gpio_port_t)SBRD_CHAIN_OUT_PORT, (en_gpio_pin_t)SBRD_CHAIN_OUT_PIN, level ? TRUE : FALSE);
}

/* RS2251 select: n = 0..7, PC13 = bit 0, PC14 = bit 1, PC15 = bit 2 */
void SBSP_MuxSelect(unsigned n)
{
    Gpio_WriteOutputIO((en_gpio_port_t)SBRD_MUX_PORT, (en_gpio_pin_t)SBRD_MUX_A_PIN, (n & 1u) ? TRUE : FALSE);
    Gpio_WriteOutputIO((en_gpio_port_t)SBRD_MUX_PORT, (en_gpio_pin_t)SBRD_MUX_B_PIN, (n & 2u) ? TRUE : FALSE);
    Gpio_WriteOutputIO((en_gpio_port_t)SBRD_MUX_PORT, (en_gpio_pin_t)SBRD_MUX_C_PIN, (n & 4u) ? TRUE : FALSE);
}

/* ---- PWM: 16 outputs at 10 kHz ------------------------------------------ */
static void pwm_set(const sbrd_pwm_t *p, uint16_t v)
{
    if (v > SBRD_PWM_PERIOD) v = SBRD_PWM_PERIOD;
    switch (p->group) {
    case SBRD_TIM_BT:   Bt_M23_CCR_Set((en_bt_unit_t)p->unit, (en_bt_m23_ccrx_t)p->ch, v); break;
    case SBRD_TIM_TIM3: Tim3_M23_CCR_Set((en_tim3_m23_ccrx_t)p->ch, v); break;
    case SBRD_TIM_ADT:  Adt_SetCompareValue((en_adt_unit_t)p->unit, (en_adt_compare_t)p->ch, v); break;
    }
}

void SBSP_SetCharge(unsigned slot, uint16_t compare)
{
    if (slot < SBRD_SLOTS) pwm_set(&SBRD_CHARGE_PWM[slot], compare);
}

void SBSP_SetDischarge(unsigned slot, uint16_t compare)
{
    if (slot < SBRD_SLOTS) pwm_set(&SBRD_DISCHARGE_PWM[slot], compare);
}

void SBSP_AllStagesOff(void)
{
    for (unsigned s = 0; s < SBRD_SLOTS; s++) {
        SBSP_SetCharge(s, SBRD_CHARGE_OFF);
        SBSP_SetDischarge(s, SBRD_DISCHARGE_OFF);
    }
}

void SBSP_PwmInit(void)
{
    stc_tim3_mode23_config_t     t3;
    stc_tim3_m23_compare_config_t t3c;
    stc_bt_mode23_config_t       bt;
    stc_bt_m23_compare_config_t  btc;
    stc_adt_basecnt_cfg_t        adt;
    stc_adt_CHxX_port_cfg_t      adtp;
    unsigned i;

    Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE);
    Sysctrl_SetPeripheralGate(SysctrlPeripheralTim3, TRUE);
    Sysctrl_SetPeripheralGate(SysctrlPeripheralBaseTim, TRUE);
    Sysctrl_SetPeripheralGate(SysctrlPeripheralAdvTim, TRUE);

    /* TIM3: 4 outputs, start compare 2000 (vendor), set to "off" below */
    for (i = 0; i < 4u; i++)
        io_af(SBRD_PWM_PINS_TIM3[i].port, SBRD_PWM_PINS_TIM3[i].pin, SBRD_PWM_PINS_TIM3[i].af);
    DDL_ZERO_STRUCT(t3);
    t3.enWorkMode = Tim3WorkMode2;          /* binary struct: {2,0,0,0,1,0,...} */
    t3.enCT       = Tim3Timer;
    t3.enPRS      = Tim3PCLKDiv1;
    t3.enCntDir   = Tim3CntUp;
    t3.enPWMTypeSel = Tim3IndependentPWM;
    Tim3_Mode23_Init(&t3);
    Tim3_M23_ARRSet(SBRD_PWM_PERIOD, TRUE);
    for (i = 0; i < 4u; i++)
        Tim3_M23_CCR_Set((en_tim3_m23_ccrx_t)i, 2000u);
    DDL_ZERO_STRUCT(t3c);
    t3c.enCh0ACmp = Tim3PWMMode2;           /* binary: 6 = PWM mode 2 */
    t3c.enCh0APolarity = Tim3PortPositive;
    t3c.bCh0ACmpBufEn = TRUE;
    t3c.enCh0BCmp = Tim3PWMMode2;
    t3c.enCh0BPolarity = Tim3PortPositive;
    t3c.bCH0BCmpBufEn = TRUE;
    Tim3_M23_PortOutput_Cfg(Tim3CH0, &t3c);
    Tim3_M23_PortOutput_Cfg(Tim3CH1, &t3c);
    Tim3_M23_Cnt16Set(0);
    Tim3_M23_EnPWM_Output(TRUE, FALSE);

    /* Base timers TIM0..2: 6 outputs */
    for (i = 0; i < 6u; i++)
        io_af(SBRD_PWM_PINS_BT[i].port, SBRD_PWM_PINS_BT[i].pin, SBRD_PWM_PINS_BT[i].af);
    DDL_ZERO_STRUCT(bt);
    bt.enWorkMode = BtWorkMode2;
    bt.enCT       = BtTimer;
    bt.enPRS      = BtPCLKDiv1;
    bt.enCntDir   = BtCntUp;
    bt.enPWMTypeSel = BtIndependentPWM;
    DDL_ZERO_STRUCT(btc);
    btc.enCh0ACmp = BtPWMMode2;
    btc.enCh0APolarity = BtPortPositive;
    btc.bCh0ACmpBufEn = TRUE;
    btc.enCh0BCmp = BtPWMMode2;
    btc.enCh0BPolarity = BtPortPositive;
    btc.bCH0BCmpBufEn = TRUE;
    for (i = 0; i < 3u; i++) {
        Bt_Mode23_Init((en_bt_unit_t)i, &bt);
        Bt_M23_ARRSet((en_bt_unit_t)i, SBRD_PWM_PERIOD, TRUE);
        Bt_M23_CCR_Set((en_bt_unit_t)i, BtCCR0A, 2000u);
        Bt_M23_CCR_Set((en_bt_unit_t)i, BtCCR0B, 2000u);
        Bt_M23_PortOutput_Cfg((en_bt_unit_t)i, &btc);
        Bt_M23_Cnt16Set((en_bt_unit_t)i, 0);
        Bt_M23_EnPWM_Output((en_bt_unit_t)i, TRUE, FALSE);
    }

    /* Advanced timers TIM4..6: 6 outputs */
    for (i = 0; i < 6u; i++)
        io_af(SBRD_PWM_PINS_ADT[i].port, SBRD_PWM_PINS_ADT[i].pin, SBRD_PWM_PINS_ADT[i].af);
    DDL_ZERO_STRUCT(adt);
    adt.enCntMode = AdtSawtoothMode;
    adt.enCntDir  = AdtCntUp;
    adt.enCntClkDiv = AdtClkPClk0;
    DDL_ZERO_STRUCT(adtp);
    adtp.enCap     = AdtCHxCompareOutput;   /* binary struct: {0,1,1,0,0,...} */
    adtp.bOutEn    = TRUE;
    adtp.enPerc    = AdtCHxPeriodLow;
    adtp.enCmpc    = AdtCHxCompareHigh;
    adtp.enStaStp  = AdtCHxStateSelSS;
    for (i = 0; i < 3u; i++) {
        Adt_Init((en_adt_unit_t)i, &adt);
        Adt_SetPeriod((en_adt_unit_t)i, SBRD_PWM_PERIOD);
        Adt_SetCompareValue((en_adt_unit_t)i, AdtCompareA, 1000u);
        Adt_SetCompareValue((en_adt_unit_t)i, AdtCompareB, 1000u);
        Adt_CHxXPortCfg((en_adt_unit_t)i, AdtCHxA, &adtp);
        Adt_CHxXPortCfg((en_adt_unit_t)i, AdtCHxB, &adtp);
    }
    /* The output-polarity fields above are DDL-style defaults, not copied
     * byte for byte; confirm on the board (scope, no battery, main power OFF)
     * that SBRD_CHARGE_OFF / SBRD_DISCHARGE_OFF really keep each stage off. */

    SBSP_AllStagesOff();                     /* vendor does this right after start */
    Tim3_M23_Run();
    for (i = 0; i < 3u; i++) Bt_M23_Run((en_bt_unit_t)i);
    for (i = 0; i < 3u; i++) Adt_StartCount((en_adt_unit_t)i);
    SBSP_AllStagesOff();
}

/* ---- Host link: UART0 115200 8N1 ----------------------------------------- */
void SBSP_UartInit(void)
{
    stc_gpio_config_t g;
    stc_uart_config_t u;
    stc_uart_baud_t   b;

    Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE);
    Sysctrl_SetPeripheralGate(SysctrlPeripheralUart0, TRUE);
    Sysctrl_SetPeripheralGate(SysctrlPeripheralDma, TRUE);

    DDL_ZERO_STRUCT(g);
    g.enDir = GpioDirOut;
    Gpio_Init((en_gpio_port_t)SBRD_UART_TX_PORT, (en_gpio_pin_t)SBRD_UART_TX_PIN, &g);
    Gpio_SetAfMode((en_gpio_port_t)SBRD_UART_TX_PORT, (en_gpio_pin_t)SBRD_UART_TX_PIN, (en_gpio_af_t)SBRD_UART_AF);
    g.enDir = GpioDirIn;
    Gpio_Init((en_gpio_port_t)SBRD_UART_RX_PORT, (en_gpio_pin_t)SBRD_UART_RX_PIN, &g);
    Gpio_SetAfMode((en_gpio_port_t)SBRD_UART_RX_PORT, (en_gpio_pin_t)SBRD_UART_RX_PIN, (en_gpio_af_t)SBRD_UART_AF);

    DDL_ZERO_STRUCT(u);
    u.enRunMode = UartMode1;                 /* 8N1 */
    Uart_Init(UARTCH0, &u);
    Uart_SetClkDiv(UARTCH0, Uart8Or16Div);
    DDL_ZERO_STRUCT(b);
    b.u32Pclk = Sysctrl_GetPClkFreq();
    b.enRunMode = UartMode1;
    b.u32Baud = SBRD_UART_BAUD;
    Uart_SetBaud(UARTCH0, Uart_CalScnt(UARTCH0, &b));
    Uart_EnableFunc(UARTCH0, UartRx);
    /* Vendor: RX through a DMA ring (HostLink_DmaInit), TX buffered. */
}

/* ---- ADC: PA1..PA3 analog, 3-channel sequence ---------------------------- */
void SBSP_AdcPinsInit(void)
{
    stc_gpio_config_t g;
    Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE);
    Sysctrl_SetPeripheralGate(SysctrlPeripheralAdcBgr, TRUE);
    DDL_ZERO_STRUCT(g);
    g.enDir = GpioDirIn;
    Gpio_Init((en_gpio_port_t)SBRD_ADC_PORT, (en_gpio_pin_t)SBRD_ADC_PIN0, &g);
    Gpio_SetAnalogMode((en_gpio_port_t)SBRD_ADC_PORT, (en_gpio_pin_t)SBRD_ADC_PIN0);
    Gpio_Init((en_gpio_port_t)SBRD_ADC_PORT, (en_gpio_pin_t)SBRD_ADC_PIN1, &g);
    Gpio_SetAnalogMode((en_gpio_port_t)SBRD_ADC_PORT, (en_gpio_pin_t)SBRD_ADC_PIN1);
    Gpio_Init((en_gpio_port_t)SBRD_ADC_PORT, (en_gpio_pin_t)SBRD_ADC_PIN2, &g);
    Gpio_SetAnalogMode((en_gpio_port_t)SBRD_ADC_PORT, (en_gpio_pin_t)SBRD_ADC_PIN2);
    /* Sequence AIN1, AIN2, AIN3 with interrupt on IRQ 24 as in Adc_Init;
     * configure the ADC itself with your DDL's Adc_Init / Adc_ConfigSqrMode. */
}
