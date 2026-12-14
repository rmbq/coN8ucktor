/*
 * bsp_host.c - board bring-up for the N Series screen/USB board (DT52048, HC32F460-compatible),
 * written on the HDSC hc32f46x DDL the vendor firmware uses.
 *
 * Every argument value mirrors a call in NXHOSTP 2.2.0.4 (docs/hardware.md).
 * Builds against the HC32F460 DDL 2.2.1 (PlatformIO framework-hc32f46x-ddl,
 * see screen_fw/). Enum values were checked against the vendor binary.
 *
 * Not included (stays your code): GUI, the slave link protocol, USB class.
 */
#include "hc32_ddl.h"
#include "board_host.h"
#include "bsp_host.h"

/* ------------------------------------------------------------------------- */
/* Clocks: mirrors SystemClock_Init (0x00021844)                             */
/* ------------------------------------------------------------------------- */
void BSP_ClockInit(void)
{
    const int hrc16 = BRD_HRC_IS_16MHZ();
    stc_clk_sysclk_cfg_t sys = {0};
    stc_clk_mpll_cfg_t   mpll = {0};
    stc_clk_upll_cfg_t   upll = {0};
    stc_sram_config_t    sram = {0};

    sys.enHclkDiv  = ClkSysclkDiv1;
    sys.enExclkDiv = ClkSysclkDiv2;
    sys.enPclk0Div = ClkSysclkDiv1;
    sys.enPclk1Div = ClkSysclkDiv2;
    sys.enPclk2Div = ClkSysclkDiv4;
    sys.enPclk3Div = ClkSysclkDiv4;
    sys.enPclk4Div = ClkSysclkDiv2;
    CLK_SysClkConfig(&sys);
    CLK_SetPeriClkSource(ClkPeriSrcPclk);

    /* No crystal found on the board (PH0/PH1, pins 5/6). The vendor calls
     * CLK_XtalCmd(Enable) but then waits on flag 0 = HRC stable, never on
     * XTAL ready; the XTAL is left unused here. */
    CLK_HrcCmd(Enable);
    while (CLK_GetFlagStatus(ClkFlagHRCRdy) != Set) { }

    /* PLL source: HRC (see docs/hardware.md 1.1). Select it explicitly so the
     * result does not depend on what the bootloader left in CMU_PLLCFGR. */
    CLK_SetPllSource(ClkPllSrcHRC);

    mpll.pllmDiv = hrc16 ? 1u : 2u;
    mpll.plln    = hrc16 ? 21u : 32u;
    mpll.PllpDiv = 2u;
    mpll.PllqDiv = 2u;
    mpll.PllrDiv = 2u;
    CLK_MpllConfig(&mpll);

    /* Flash and SRAM wait states before the clock goes up (vendor order) */
    EFM_Unlock();
    EFM_SetLatency(EFM_LATENCY_5);
    EFM_Lock();
    PWC_Fcg0PeriphClockCmd(PWC_FCG0_PERIPH_SRAMH | PWC_FCG0_PERIPH_SRAM12 |
                           PWC_FCG0_PERIPH_SRAM3 | PWC_FCG0_PERIPH_SRAMRET, Enable);
    sram.u8SramIdx     = 0x0Fu;       /* all blocks */
    sram.enSramRC      = SramCycle5;  /* binary: {0x0F, 4, 5, 0, 0} */
    sram.enSramWC      = SramCycle6;
    sram.enSramEccMode = EccMode0;
    sram.enSramEccOp   = SramNmi;
    sram.enSramPyOp    = SramNmi;
    SRAM_Init(&sram);

    CLK_MpllCmd(Enable);
    while (CLK_GetFlagStatus(ClkFlagMPLLRdy) != Set) { }
    CLK_SetSysClkSource(CLKSysSrcMPLL);

    upll.pllmDiv = 2u;
    upll.plln    = hrc16 ? 36u : 24u;
    upll.PllpDiv = hrc16 ? 6u : 5u;
    upll.PllqDiv = hrc16 ? 6u : 5u;
    upll.PllrDiv = hrc16 ? 6u : 5u;
    CLK_UpllConfig(&upll);
    CLK_UpllCmd(Enable);
    while (CLK_GetFlagStatus(ClkFlagUPLLRdy) != Set) { }
    CLK_SetUsbClkSource(ClkUsbSrcUpllp);       /* value 0x0B in the binary: UPLLP, 48 MHz */
}

/* ------------------------------------------------------------------------- */
/* GPIO: mirrors Reset_Handler, Key_GpioInit, Lcd_GpioInit, Board_GpioInit    */
/* ------------------------------------------------------------------------- */
static void out_pin(en_port_t port, uint16_t pin)
{
    stc_port_init_t c = {0};
    c.enPinMode  = Pin_Mode_Out;
    c.enPinDrv   = Pin_Drv_L;
    c.enPinOType = Pin_OType_Cmos;
    PORT_Init(port, pin, &c);
}

void BSP_GpioInit(int keep_swd)
{
    stc_port_init_t c = {0};

    /* Stock firmware: TDO/TDI/TRST freed in Reset_Handler (0x1C), then ALL
     * debug pins including SWD in Key_GpioInit (0x1F). Keep SWD for development. */
    PORT_DebugPortSetting(TDO_SWO | TDI | TRST, Disable);
    if (!keep_swd)
        PORT_DebugPortSetting(TCK_SWCLK | TMS_SWDIO, Disable);

    /* Button PB4: input, pull-up */
    c.enPinMode = Pin_Mode_In;
    c.enPullUp  = Enable;
    PORT_Init((en_port_t)BRD_KEY_PORT, BRD_KEY_PIN, &c);

    /* PA15: CH442E select, low as stock (ADC_Task sets it high later) */
    out_pin((en_port_t)BRD_USB_SEL_PORT, BRD_USB_SEL_PIN);
    PORT_ResetBits((en_port_t)BRD_USB_SEL_PORT, BRD_USB_SEL_PIN);

    /* LCD control lines, CS and RST idle high */
    out_pin((en_port_t)BRD_LCD_CS_PORT,  BRD_LCD_CS_PIN);
    out_pin((en_port_t)BRD_LCD_RST_PORT, BRD_LCD_RST_PIN);
    out_pin((en_port_t)BRD_LCD_DC_PORT,  BRD_LCD_DC_PIN);
    PORT_SetBits((en_port_t)BRD_LCD_CS_PORT, BRD_LCD_CS_PIN | BRD_LCD_RST_PIN);

    /* Chain-out PB5 stays low until the slave handshake succeeds */
    out_pin((en_port_t)BRD_CHAIN_OUT_PORT, BRD_CHAIN_OUT_PIN);
    PORT_ResetBits((en_port_t)BRD_CHAIN_OUT_PORT, BRD_CHAIN_OUT_PIN);
}

int BSP_KeyPressed(void)
{
    return PORT_GetBit((en_port_t)BRD_KEY_PORT, (en_pin_t)BRD_KEY_PIN) == Reset;
}

void BSP_ChainOutEnable(void)
{
    PORT_SetBits((en_port_t)BRD_CHAIN_OUT_PORT, BRD_CHAIN_OUT_PIN);
}

/* ------------------------------------------------------------------------- */
/* LCD SPI: mirrors Lcd_GpioInit (0x00018EC2)                                */
/* ------------------------------------------------------------------------- */
void BSP_LcdSpiInit(void)
{
    stc_spi_init_t s = {0};

    PWC_Fcg1PeriphClockCmd(BRD_LCD_SPI_FCG1, Enable);
    PORT_SetFunc((en_port_t)BRD_LCD_MOSI_PORT, BRD_LCD_MOSI_PIN, (en_port_func_t)BRD_LCD_MOSI_FUNC, Disable);
    PORT_SetFunc((en_port_t)BRD_LCD_SCK_PORT,  BRD_LCD_SCK_PIN,  (en_port_func_t)BRD_LCD_SCK_FUNC,  Disable);

    s.enClkDiv           = SpiClkDiv4;            /* PCLK1/4 */
    s.enSckPolarity      = SpiSckIdleLevelLow;     /* mode 0 */
    s.enSckPhase         = SpiSckOddSampleEvenChange;
    s.enDataLength       = SpiDataLengthBit8;
    s.enFirstBitPosition = SpiFirstBitPositionMSB;
    s.enFrameNumber      = SpiFrameNumber1;
    s.enWorkMode         = SpiWorkMode3Line;       /* CS is PB14, driven by software */
    s.enTransMode        = SpiTransOnlySend;
    s.enMasterSlaveMode  = SpiModeMaster;
    SPI_Init((M4_SPI_TypeDef *)BRD_LCD_SPI_BASE, &s);
    SPI_Cmd((M4_SPI_TypeDef *)BRD_LCD_SPI_BASE, Enable);
}

/* ------------------------------------------------------------------------- */
/* Backlight / LED / buzzer PWM: mirrors Board_GpioInit (0x000204A0)         */
/* ------------------------------------------------------------------------- */
void BSP_PwmInit(void)
{
    stc_timera_base_init_t    b = {0};
    stc_timera_compare_init_t c = {0};

    PWC_Fcg2PeriphClockCmd(PWC_FCG2_PERIPH_TIMA1 | PWC_FCG2_PERIPH_TIMA2 | PWC_FCG2_PERIPH_TIMA3, Enable);
    PWC_Fcg0PeriphClockCmd(PWC_FCG0_PERIPH_AOS, Enable);     /* FCG0 bit 17 */

    PORT_SetFunc((en_port_t)BRD_BUZZER_PIN_PORT, BRD_BUZZER_PIN, (en_port_func_t)BRD_BUZZER_PIN_FUNC, Disable);
    PORT_SetFunc((en_port_t)BRD_LED_PORT, BRD_LED_PIN, (en_port_func_t)BRD_LED_FUNC, Disable);
    PORT_SetFunc((en_port_t)BRD_BACKLIGHT_PORT, BRD_BACKLIGHT_PIN, (en_port_func_t)BRD_BACKLIGHT_FUNC, Disable);

    b.enClkDiv     = TimeraPclkDiv1;
    b.enCntMode    = TimeraCountModeSawtoothWave;
    b.enCntDir     = TimeraCountDirUp;
    b.u16PeriodVal = BRD_PWM_PERIOD;
    TIMERA_BaseInit((M4_TMRA_TypeDef *)BRD_TMRA1_BASE, &b);
    TIMERA_BaseInit((M4_TMRA_TypeDef *)BRD_TMRA2_BASE, &b);

    b.enClkDiv     = TimeraPclkDiv64;
    b.u16PeriodVal = BRD_BUZZER_PERIOD;
    TIMERA_BaseInit((M4_TMRA_TypeDef *)BRD_TMRA3_BASE, &b);

    c.u16CompareVal        = 0;
    c.enStartCountOutput   = TimeraCountStartOutputHigh;
    c.enStopCountOutput    = TimeraCountStopOutputLow;
    c.enCompareMatchOutput = TimeraCompareMatchOutputLow;
    c.enPeriodMatchOutput  = TimeraPeriodMatchOutputHigh;
    c.enSpecifyOutput      = TimeraSpecifyOutputInvalid;
    TIMERA_CompareInit((M4_TMRA_TypeDef *)BRD_BACKLIGHT_TMRA, (en_timera_channel_t)(BRD_BACKLIGHT_CH - 1u), &c);
    TIMERA_CompareInit((M4_TMRA_TypeDef *)BRD_LED_TMRA,       (en_timera_channel_t)(BRD_LED_CH - 1u), &c);
    TIMERA_CompareInit((M4_TMRA_TypeDef *)BRD_BUZZER_TMRA,    (en_timera_channel_t)(BRD_BUZZER_CH - 1u), &c);
    /* The vendor's compare structs differ per unit; the output-level settings
     * above are a sensible default, not a copy. Verify polarity on the board. */

    TIMERA_Cmd((M4_TMRA_TypeDef *)BRD_TMRA1_BASE, Enable);
    TIMERA_Cmd((M4_TMRA_TypeDef *)BRD_TMRA2_BASE, Enable);
}

void BSP_BacklightSet(uint16_t compare)
{
    TIMERA_SetCompareValue((M4_TMRA_TypeDef *)BRD_BACKLIGHT_TMRA, (en_timera_channel_t)(BRD_BACKLIGHT_CH - 1u), compare);
    TIMERA_CompareCmd((M4_TMRA_TypeDef *)BRD_BACKLIGHT_TMRA, (en_timera_channel_t)(BRD_BACKLIGHT_CH - 1u), Enable);
}

void BSP_LedSet(uint16_t compare)
{
    TIMERA_SetCompareValue((M4_TMRA_TypeDef *)BRD_LED_TMRA, (en_timera_channel_t)(BRD_LED_CH - 1u), compare);
    TIMERA_CompareCmd((M4_TMRA_TypeDef *)BRD_LED_TMRA, (en_timera_channel_t)(BRD_LED_CH - 1u), Enable);
}

void BSP_Buzzer(uint16_t period, int on)
{
    M4_TMRA_TypeDef *t = (M4_TMRA_TypeDef *)BRD_BUZZER_TMRA;
    if (on) {
        TIMERA_SetPeriodValue(t, period);
        TIMERA_SetCompareValue(t, (en_timera_channel_t)(BRD_BUZZER_CH - 1u), (uint16_t)(period / 2u));
        TIMERA_CompareCmd(t, (en_timera_channel_t)(BRD_BUZZER_CH - 1u), Enable);
        TIMERA_Cmd(t, Enable);
    } else {
        TIMERA_Cmd(t, Disable);
        TIMERA_CompareCmd(t, (en_timera_channel_t)(BRD_BUZZER_CH - 1u), Disable);
    }
}

/* ------------------------------------------------------------------------- */
/* Serial links: mirrors PcUart_Init (0x00022100), SlaveUart_Init (0x000222F0) */
/* ------------------------------------------------------------------------- */
static void uart_init(M4_USART_TypeDef *u, uint32_t fcg1,
                      en_port_t txp, uint16_t txpin, uint32_t txf,
                      en_port_t rxp, uint16_t rxpin, uint32_t rxf)
{
    stc_usart_uart_init_t c = {0};

    PWC_Fcg1PeriphClockCmd(fcg1, Enable);
    PORT_SetFunc(txp, txpin, (en_port_func_t)txf, Disable);
    PORT_SetFunc(rxp, rxpin, (en_port_func_t)rxf, Disable);

    c.enClkMode      = UsartIntClkCkNoOutput;
    c.enClkDiv       = UsartClkDiv_1;
    c.enDataLength   = UsartDataBits8;
    c.enDirection    = UsartDataLsbFirst;
    c.enStopBit      = UsartOneStopBit;
    c.enParity       = UsartParityNone;
    c.enSampleMode   = UsartSampleBit8;
    c.enDetectMode   = UsartStartBitFallEdge;
    c.enHwFlow       = UsartRtsEnable;
    USART_UART_Init(u, &c);
    USART_SetBaudrate(u, BRD_UART_BAUD);
    USART_FuncCmd(u, UsartRx, Enable);
    USART_FuncCmd(u, UsartTx, Enable);
    /* Stock firmware: RX by interrupt into a ring buffer, TX by DMA
     * (PC: DMA1 ch2, slave: DMA2 ch1). Register your IRQs with enIrqRegistration. */
}

void BSP_PcUartInit(void)
{
    /* Uses PA13/PA14 = SWD. Call only when SWD is not needed. */
    uart_init((M4_USART_TypeDef *)BRD_PC_UART_BASE, BRD_PC_UART_FCG1,
              (en_port_t)BRD_PC_TX_PORT, BRD_PC_TX_PIN, BRD_PC_TX_FUNC,
              (en_port_t)BRD_PC_RX_PORT, BRD_PC_RX_PIN, BRD_PC_RX_FUNC);
}

void BSP_SlaveUartInit(void)
{
    uart_init((M4_USART_TypeDef *)BRD_SLAVE_UART_BASE, BRD_SLAVE_UART_FCG1,
              (en_port_t)BRD_SLAVE_TX_PORT, BRD_SLAVE_TX_PIN, BRD_SLAVE_TX_FUNC,
              (en_port_t)BRD_SLAVE_RX_PORT, BRD_SLAVE_RX_PIN, BRD_SLAVE_RX_FUNC);
}

/* ------------------------------------------------------------------------- */
/* USB pins: mirrors USB_OTG_BSP_Init (0x0002D5B6)                            */
/* ------------------------------------------------------------------------- */
void BSP_UsbPinsInit(void)
{
    PORT_SetFunc((en_port_t)BRD_USB_DM_PORT, BRD_USB_DM_PIN, (en_port_func_t)BRD_USB_FUNC, Disable);
    PORT_SetFunc((en_port_t)BRD_USB_DP_PORT, BRD_USB_DP_PIN, (en_port_func_t)BRD_USB_FUNC, Disable);
    PWC_Fcg1PeriphClockCmd(PWC_FCG1_PERIPH_USBFS, Enable);
}

/* ------------------------------------------------------------------------- */
/* Input voltage: polled single conversion (the stock firmware uses TMR0_2   */
/* triggers + DMA2 ch3 and averages; see docs/hardware.md 1.6)               */
/* ------------------------------------------------------------------------- */
void BSP_VinInit(void)
{
    stc_port_init_t p = {0};
    stc_adc_init_t  a = {0};
    stc_adc_ch_cfg_t ch = {0};
    uint8_t st = 0x40u;

    PWC_Fcg3PeriphClockCmd(PWC_FCG3_PERIPH_ADC1, Enable);
    p.enPinMode = Pin_Mode_Ana;
    PORT_Init((en_port_t)BRD_VIN_PORT, BRD_VIN_PIN, &p);

    a.enResolution = AdcResolution_12Bit;
    a.enDataAlign  = AdcDataAlign_Right;
    a.enAutoClear  = AdcClren_Enable;
    a.enScanMode   = AdcMode_SAOnce;
    ADC_Init(M4_ADC1, &a);

    ch.u32Channel  = ADC1_CH3;            /* PA3 */
    ch.u8Sequence  = ADC_SEQ_A;
    ch.pu8SampTime = &st;
    ADC_AddAdcChannel(M4_ADC1, &ch);
}

uint32_t BSP_VinRead_mV(void)
{
    uint16_t raw = 0;
    ADC_PollingSa(M4_ADC1, &raw, 1u, 10u);
    return BRD_VIN_MV(raw);
}

/* ------------------------------------------------------------------------- */
/* Boot request: mirrors PcCmd_AppUpdateReset (0x0001A50C)                    */
/* ------------------------------------------------------------------------- */
void BSP_RebootToBootloader(void)
{
    volatile uint16_t *ret = (volatile uint16_t *)BRD_BOOT_MAGIC_ADDR;
    for (unsigned i = 0; i < 6u; i++)
        ret[i] = BRD_BOOT_MAGIC_ENTER_BOOTLOADER;
    NVIC_SystemReset();
}

void BSP_WatchdogFeed(void)
{
    SWDT_RefreshCounter();       /* stock: writes 0x0123, 0x3210 to SWDT_RR */
}
